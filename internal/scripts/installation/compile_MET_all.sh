#!/bin/bash
#
# Compile and install MET
# (Model Evaluation Tools)
#================================================
#
# This compile_MET_all.sh script expects certain environment
# variables to be set:
# TEST_BASE, COMPILER (or COMPILER_FAMILY and COMPILER_VERSION),
# MET_SUBDIR, MET_TARBALL, and USE_MODULES.
#
# If compiling support for Python embedding, users will need to
# set MET_PYTHON, MET_PYTHON_BIN_EXE, MET_PYTHON_CC, and MET_PYTHON_LD.
# Users can directly set the python module to be loaded by setting
# either PYTHON_MODULE or by setting PYTHON_NAME and PYTHON_VERSION:
# - PYTHON_MODULE (only used if USE_MODULES=TRUE) - format is the name
#   of the Python module to load followed by an underscore and then the
#   version number (e.g. python_3.10.4, The script will then run "module
#   load python/3.10.4")
# - PYTHON_NAME = python (or e.g. python3, etc.)
# - PYTHON_VERSION = 3.10.4
#
# For a description of these and other variables, visit the MET
# downloads page under "Sample Script For Compiling External
# Libraries And MET":
# https://dtcenter.org/community-code/model-evaluation-tools-met/download
#
# An easy way to set these necessary environment variables is
# in an environment configuration file (for example,
# install_met_env.<machine_name>).  This script and example
# environment config files for various machines can be found in
# the MET GitHub repository in the scripts/installation directory:
# https://github.com/dtcenter/MET
#
# USAGE: compile_MET_all.sh install_met_env.<machine_name>
#
# The compile_MET_all.sh script will compile and install MET and its
# external library dependencies, if needed, including:
# PROJ (with dependency SQLITE >= 3.11), GSL, BUFRLIB, 
# GRIB2C (with dependencies Z, PNG, AEC, JASPER, JPEG), HDF5, NETCDF (C and CXX), 
# HDF4 (optional for MODIS-Regrid and lidar2nc), and HDFEOS (optional for
# MODIS-Regrid and lidar2nc).
#
# If these libraries have already been installed and don't need to be
# reinstalled or if you are compiling on a machine that uses modulefiles
# and you'd like to make use of the existing dependent libraries on
# your machine, there are more environment variables that you will
# need to set to let MET know where the library and header files are.
# Please supply values for the following environment variables
# in the input environment configuration file (install_met_env.<machine_name>:
# MET_GRIB2CLIB, MET_GRIB2CINC, GRIB2CLIB_NAME, MET_BUFRLIB, BUFRLIB_NAME, 
# MET_HDF5, MET_NETCDF, MET_PROJ, MET_GSL, LIB_LIBAEC, LIB_JASPER, LIB_LIBPNG, LIB_Z,
# LIB_JPEG, SQLITE_INCLUDE_DIR, SQLITE_LIB_DIR, TIFF_INCLUDE_DIR, TIFF_LIB_DIR.
#
# The optional libraries ecKit and atlas offer support for unstructured
# grids. The optional libraries HDF4 and HDFEOS offer support for
# MODIS-Regrid and lidar2nc. To enable building of these libraries,
# set the compile flags for the library (e.g. COMPILE_ECKIT, COMPILE_ATLAS,
# COMPILE_HDF, COMPILE_HDFEOS) to any value in the environment config
# file. If these libraries have already been installed and don't need
# to be reinstalled, please supply values for the following environment
# variables in the input environment configuration file
# (install_met_env.<machine_name>): MET_ECKIT, MET_ATLAS, MET_HDF, MET_HDFEOS.
#
# Users can speed up the compilation of MET and its dependent libraries
# by adding the following to their environment configuration file:
# export MAKE_ARGS=-j #
# replacing the # with the number of cores to use (integer) or simply
# specifying:
# export MAKE_ARGS=-j
# with no integer argument to start as many processes in parallel as
# possible.
#
# MET is built with CMake (version 3.20 or later) by default. The build
# type defaults to RelWithDebInfo and can be changed by setting
# CMAKE_BUILD_TYPE. To build MET with configure and make instead, add
# the following to the environment configuration file:
# export USE_CMAKE=FALSE
# The configure and make build is deprecated and will be removed in a
# future release.
#================================================

# print command, run it, then error and exit if non-zero value is returned
function run_cmd {
  echo $*
  eval "$@"
  ret=$?
  if [[ $ret != 0 ]]; then
    echo "ERROR: Command returned with non-zero ($ret) status: $*"
    exit $ret
  fi
}

# print command, run it, then error and but don't exit if non-zero value is returned
function run_cmd_no_exit {
  echo $*
  eval "$@"
  ret=$?
  if [[ $ret != 0 ]]; then
    echo "ERROR: Command returned with non-zero ($ret) status: $*"
  fi

  return $ret
}

# Patch NCEPLIBS-bufr to work around a GNU Fortran 14/15 defect that
# breaks compressed BUFR encoding (dtcenter/MET#3590).
function patch_bufrlib_gfortran {
  local fc_major
  if [[ -z "${FC}" ]] || ! "${FC}" --version 2>/dev/null | head -1 | grep -q "GNU Fortran"; then
    return 0
  fi
  fc_major=$("${FC}" -dumpversion 2>/dev/null | cut -d'.' -f1)
  if [[ "${fc_major}" != "14" && "${fc_major}" != "15" ]]; then
    return 0
  fi

  local src=$1/src
  if ! grep -q '^  character\*(:), allocatable :: catx(:,:)$' ${src}/modules_arrs.F90 || \
     ! grep -q '^  character\*(:), allocatable :: cstr(:)$'   ${src}/modules_arrs.F90; then
    echo "WARNING: Not patching bufrlib for GNU Fortran ${fc_major} since its source does not match the expected version."
    return 0
  fi

  echo "Patching bufrlib to work around a GNU Fortran ${fc_major} defect in compressed BUFR encoding (dtcenter/MET#3590)."
  sed -i.orig \
    -e 's/^  character\*(:), allocatable :: catx(:,:)$/  type catx_t; character*(:), allocatable :: catx(:,:); end type catx_t; type(catx_t) :: cmprs/' \
    -e 's/^  character\*(:), allocatable :: cstr(:)$/  type cstr_t; character*(:), allocatable :: cstr(:); end type cstr_t; type(cstr_t) :: cmprx/' \
    ${src}/modules_arrs.F90
  sed -i.orig \
    -e 's/:: catx(/:: cmprs%catx(/' -e 's/deallocate( catx )/deallocate( cmprs%catx )/' \
    -e 's/:: cstr(/:: cmprx%cstr(/' -e 's/deallocate( cstr )/deallocate( cmprx%cstr )/' \
    ${src}/arallocf.F90
  sed -i.orig -e 's/catx(/cmprs%catx(/g' -e 's/cstr(/cmprx%cstr(/g' ${src}/compress.F90
  sed -i.orig -e 's/catx(/cmprs%catx(/g' ${src}/readwriteval.F90

  # Confirm that every reference to catx and cstr was rewritten
  local nchk=$(cat ${src}/modules_arrs.F90 ${src}/arallocf.F90 ${src}/compress.F90 ${src}/readwriteval.F90 | \
               grep -c 'cmprs%catx\|cmprx%cstr\|type(catx_t)\|type(cstr_t)')
  if [[ ${nchk} -ne 14 ]]; then
    echo "ERROR: Patching bufrlib for GNU Fortran ${fc_major} changed ${nchk} lines rather than the 14 expected." >&2
    exit 1
  fi
}

# Patch NCEPLIBS-g2c to decode 17 to 24 bit CCSDS/AEC compressed GRIB2
# data packed in 3 bytes per value (NOAA-EMC/NCEPLIBS-g2c#617).
function patch_g2c_aec_3byte {
  local src=$1/src/aecunpack.c
  if [[ ! -f "${src}" ]] || grep -q 'AEC_DATA_3BYTE' "${src}"; then
    return 0
  fi
  if ! grep -q '^        if (nbytes == 3)$' "${src}" || \
     ! grep -q 'ccsds_flags = idrstmpl\[5\];' "${src}" || \
     ! grep -q -e '^#include "grib2_int.h"$' -e '^#include <libaec.h>$' "${src}"; then
    echo "WARNING: Not patching g2c for 24-bit CCSDS/AEC data since its source does not match the expected version."
    return 0
  fi

  echo "Patching g2c to decode 24-bit CCSDS/AEC compressed GRIB2 data (dtcenter/MET#3399)."
  local sed_args=(-e 's/^        if (nbytes == 3)$/        if (nbytes == 3 \&\& !(ccsds_flags \& AEC_DATA_3BYTE))/')
  if ! grep -q '^#include <libaec.h>$' "${src}"; then
    sed_args+=(-e 's/^#include "grib2_int.h"$/&\
#include <libaec.h>/')
  fi
  sed -i.orig "${sed_args[@]}" "${src}"

  # Confirm that the header is included and the condition was rewritten
  if ! grep -q '^#include <libaec.h>$' "${src}" || \
     ! grep -q '^        if (nbytes == 3 && !(ccsds_flags & AEC_DATA_3BYTE))$' "${src}"; then
    echo "ERROR: Patching g2c for 24-bit CCSDS/AEC data did not produce the expected source." >&2
    exit 1
  fi
}

if [[ -z $1 ]]; then
  echo
  echo "No environment configuration file provided (e.g. install_met_env.<machine_name>). Starting compilation with current environment."
else
  if [[ ! -f "$1" ]]; then
    echo "The file \"$1\" does not exist!"
    exit 1
  fi

  source $1
fi

echo
echo "TEST_BASE = ${TEST_BASE? "ERROR: TEST_BASE must be set"}"
echo "MET_SUBDIR = ${MET_SUBDIR? "ERROR: MET_SUBDIR must be set"}"
echo "MET_TARBALL = ${MET_TARBALL? "ERROR: MET_TARBALL must be set"}"
echo "USE_MODULES = ${USE_MODULES? "ERROR: USE_MODULES must be set to TRUE if using modules or FALSE otherwise"}"
if [[ -z "$COMPILER" ]] && [[ -z "$COMPILER_FAMILY" && -z "$COMPILER_VERSION" ]]; then
   echo "ERROR: COMPILER or COMPILER_FAMILY and COMPILER_VERSION must be set"
   exit 1
fi
echo ${MAKE_ARGS:+MAKE_ARGS = $MAKE_ARGS}


LIB_DIR=${TEST_BASE}/external_libs
MET_DIR=${MET_SUBDIR}

if [[ -z "${BIN_DIR_PATH}" ]]; then
  if [[ -z "${MET_INSTALL_DIR}" ]]; then
    BIN_DIR_PATH=${TEST_BASE}/bin
  else
    BIN_DIR_PATH=${MET_INSTALL_DIR}/bin
  fi
fi

if [[ -z "${MET_INSTALL_DIR}" ]]; then
  MET_INSTALL_DIR=${MET_DIR}
else
  LIB_DIR=${MET_INSTALL_DIR}
fi

TAR_DIR=${TEST_BASE}/tar_files
MET_TARBALL=${TAR_DIR}/${MET_TARBALL}

# Create directory for libraries
mkdir -p ${LIB_DIR}

# Check that tar files exist
if [[ ! -e $TAR_DIR ]]; then
  echo "TAR File directory doesn't exist: ${TAR_DIR}"
  exit 1
fi

# If MET_PYTHON_LIB is not set in the environment file, set it to the
# lib directory so it can be use to install MET with Python Embedding
# support
if [[ -z "$MET_PYTHON_LIB" ]]; then
  MET_PYTHON_LIB=${MET_PYTHON}/lib
fi


# Print library linker path
echo "LD_LIBRARY_PATH = ${LD_LIBRARY_PATH}"

# if LIB_Z is not set in the environment file, set it to the
# lib directory so it can be used to install HDF5 with zlib support
if [[ -z "$LIB_Z" ]]; then
  LIB_Z=${LIB_DIR}/lib
fi

# if TIFF is not defined in the environment file, enable its compilation                                                                                                                                                               
if [[ -z ${TIFF_INCLUDE_DIR} ]] && [[ -z ${TIFF_LIB_DIR} ]]; then
   COMPILE_TIFF=1
else
   COMPILE_TIFF=0
fi

# if SQLITE is not defined in the environment file, enable its compilation
if [[ -z ${SQLITE_INCLUDE_DIR} ]] && [[ -z ${SQLITE_LIB_DIR} ]]; then
   COMPILE_SQLITE=1
else
   COMPILE_SQLITE=0       
fi

# Constants
# Read compile options from config file (with defaults if not set)
COMPILE_ZLIB=${COMPILE_ZLIB:-0}
COMPILE_LIBPNG=${COMPILE_LIBPNG:-0}
COMPILE_LIBAEC=${COMPILE_LIBAEC:-0}
COMPILE_JASPER=${COMPILE_JASPER:-0}
COMPILE_JPEG=${COMPILE_JPEG:-0}
COMPILE_G2CLIB=${COMPILE_G2CLIB:-0}

if [[ -z ${MET_GRIB2CLIB} ]] && [[ -z ${MET_GRIB2C} ]]; then
  [[ -z ${LIB_Z} ]]      && COMPILE_ZLIB=1
  [[ -z ${LIB_LIBPNG} ]] && COMPILE_LIBPNG=1
  [[ -z ${LIB_LIBAEC} ]] && COMPILE_LIBAEC=1
  [[ -z ${LIB_JASPER} ]] && COMPILE_JASPER=1
  COMPILE_JPEG=1
  COMPILE_G2CLIB=1
fi

if [[ -z ${MET_BUFRLIB} ]]; then COMPILE_BUFRLIB=1; else COMPILE_BUFRLIB=0; fi

if [[ -z ${MET_NETCDF} ]]; then COMPILE_NETCDF=1; else COMPILE_NETCDF=0; fi


if [[ -z ${MET_PROJ} ]] && ( [[ -z ${MET_PROJLIB} ]] && [[ -z ${MET_PROJINC} ]] ); then COMPILE_PROJ=1; else COMPILE_PROJ=0; fi

if [[ -z ${MET_GSL} ]]; then COMPILE_GSL=1; else COMPILE_GSL=0; fi

# Only set COMPILE_ECKIT and COMPILE_ATLAS if you want to compile and enable support for unstructued grids
if [[ ! -z "${COMPILE_ECKIT}" ]]; then COMPILE_ECKIT=1; else COMPILE_ECKIT=0; fi
if [[ ! -z "${COMPILE_ATLAS}" ]]; then COMPILE_ATLAS=1; else COMPILE_ATLAS=0;  fi

if [[ -z ${MET_ECKIT} ]] && [[ -z ${MET_ATLAS} ]]; then
  if [[ $COMPILE_ECKIT -eq 1 && $COMPILE_ATLAS -eq 1 ]]; then
    export MET_ECKIT=${LIB_DIR}
    export MET_ATLAS=${LIB_DIR}
  fi
else
  # Only set COMPILE_ECKIT and COMPILE_ATLAS to 1 if you have already compiled ECKIT and ATLAS,
  # have set MET_ECKIT and MET_ATLAS in your configuration file, and want to enable
  # unstructured grids 
  COMPILE_ECKIT=0
  COMPILE_ATLAS=0
fi

# Only set COMPILE_HDF and COMPILE_HDFEOS if you want to compile and enable MODIS-Regrid (not widely used)
if [[ ! -z "${COMPILE_HDF}" ]]; then COMPILE_HDF=1; else COMPILE_HDF=0; fi
if [[ ! -z "${COMPILE_HDFEOS}" ]]; then COMPILE_HDFEOS=1; else COMPILE_HDFEOS=0;  fi

if [[ -z ${MET_HDF} ]] && [[ -z ${MET_HDFEOS} ]]; then
  if [[ $COMPILE_HDF -eq 1 && $COMPILE_HDFEOS -eq 1 ]]; then
    export MET_HDF=${LIB_DIR}
    export MET_HDFEOS=${LIB_DIR}
  fi
else
  # Only set COMPILE_HDF and COMPILE_HDFEOS to 1 if you have already compiled HDF4 and HDFEOS,
  # have set MET_HDF and MET_HDFEOS in your configuration file, and want to enable
  # MODIS-Regrid (not widely used)
  COMPILE_HDF=0
  COMPILE_HDFEOS=0
fi

COMPILE_MET=1

# skip compilation of MET if SKIP_MET is set
if [[ ! -z "${SKIP_MET}" ]]; then COMPILE_MET=0; fi

# skip compilation of external libraries if SKIP_LIBS is set
if [[ ! -z "${SKIP_LIBS}" ]]; then
  COMPILE_PROJ=0
  COMPILE_GSL=0
  COMPILE_BUFRLIB=0
  COMPILE_ZLIB=0
  COMPILE_LIBPNG=0
  COMPILE_LIBAEC=0
  COMPILE_JASPER=0
  COMPILE_JPEG=0
  COMPILE_G2CLIB=0
  COMPILE_ECKIT=0
  COMPILE_ATLAS=0
  COMPILE_HDF=0
  COMPILE_HDFEOS=0
  COMPILE_NETCDF=0
fi

if [[ -z ${BIN_DIR_PATH} ]]; then
  BIN_DIR_PATH=${TEST_BASE}/bin
fi

if [[ -z ${USE_MET_TAR_FILE} ]]; then
  export USE_MET_TAR_FILE=TRUE
fi

echo
echo "Compiling libraries into: ${LIB_DIR}"

if [[ ! -e ${LIB_DIR}/include ]]; then
  mkdir ${LIB_DIR}/include
fi

if [[ ! -e ${LIB_DIR}/lib ]]; then
  mkdir ${LIB_DIR}/lib
fi

# Load compiler version
if [[ -z ${COMPILER_FAMILY} ]]; then
  COMPILER_FAMILY=` echo $COMPILER | cut -d'_' -f1`
fi

# Check for "oneapi" in compiler family name
#if echo ${COMPILER_FAMILY} | grep -E "^intel"; then
if [[ ${COMPILER_FAMILY} == *intel* ]]; then
  COMPILER_FAMILY_SUFFIX=` echo $COMPILER_FAMILY | cut -d'-' -f2`
fi

if [[ -z ${COMPILER_VERSION} ]]; then
  COMPILER_VERSION=`echo $COMPILER | cut -d'_' -f2`
fi

echo "COMPILER = $COMPILER"
echo "COMPILER_FAMILY = $COMPILER_FAMILY"
echo "COMPILER_FAMILY_SUFFIX = $COMPILER_FAMILY_SUFFIX"
echo "COMPILER_VERSION = $COMPILER_VERSION"
COMPILER_MAJOR_VERSION=`echo $COMPILER_VERSION | cut -d'.' -f1`
COMPILER_MINOR_VERSION=`echo $COMPILER_VERSION | cut -d'.' -f2`

echo
echo "USE_MODULES = ${USE_MODULES}"
echo

if [[ ${USE_MODULES} = "TRUE" ]]; then
  echo "module load ${COMPILER_FAMILY}/${COMPILER_VERSION}"
  echo ${COMPILER_FAMILY}/${COMPILER_VERSION}

  module load ${COMPILER_FAMILY}/${COMPILER_VERSION}
  if [[ ${COMPILER_FAMILY} =  "PrgEnv-intel" ]]; then
    module load craype
    module switch craype craype-sandybridge
  fi
fi

# After loading the compiler module, strip any extra
# characters off of "gnu" (e.g. "gnu9")
if [[ ${COMPILER_FAMILY} == *gnu* ]]; then
    export COMPILER_FAMILY="gnu"
fi

if [[ ${COMPILER_FAMILY} = "gnu" ]]; then
  if [[ -z ${CC} ]]; then export CC=`which gcc`; fi
  if [[ -z ${CXX} ]]; then export CXX=`which g++`; fi
  if [[ -z ${FC} ]]; then export FC=`which gfortran`; fi
  if [[ -z ${F77} ]]; then export F77=`which gfortran`; fi
  if [[ -z ${F90} ]]; then export F90=`which gfortran`;  fi
elif [[ ${COMPILER_FAMILY} = "pgi" ]]; then
  if [[ -z ${CC} ]]; then export CC=`which pgcc`; fi
  if [[ -z ${CXX} ]]; then export CXX=`which pgc++`; fi
  if [[ -z ${FC} ]]; then export FC=`which pgf90`; fi
  if [[ -z ${F77} ]]; then export F77=`which pgf90`; fi
  if [[ -z ${F90} ]]; then export F90=`which pgf90`; fi
elif [[ ${COMPILER_FAMILY} == *intel* && ${CC} == "icc" ]] || \
     [[ ${COMPILER_FAMILY} == "ics" ]] || \
     [[ ${COMPILER_FAMILY} == "ips" ]] || \
     [[ ${COMPILER_FAMILY} == "intel-classic" ]] || \
     [[ ${COMPILER_FAMILY} == "PrgEnv-intel" ]]; then
  if [[ -z ${CC} ]]; then export CC=`which icc`; fi
  if [[ -z ${CXX} ]]; then export CXX=`which icpc`; fi
  if [[ -z ${FC} ]]; then export FC=`which ifort`; fi
  if [[ -z ${F77} ]]; then export F77=`which ifort`; fi
  if [[ -z ${F90} ]]; then export F90=`which ifort`; fi
elif [[ ${COMPILER_FAMILY} == *intel* ]] && [[ ${CC} == *icx* ]]; then
  if [[ -z ${CXX} ]]; then export CXX=`which icpx`; fi
  if [[ -z ${FC} ]]; then export FC=`which ifx`; fi
  if [[ -z ${F77} ]]; then export F77=`which ifx`; fi
  if [[ -z ${F90} ]]; then export F90=`which ifx`; fi
elif [[ ${COMPILER_FAMILY_SUFFIX} == oneapi ]]; then
  if [[ -z ${CC} ]]; then export CC=`which icc`; fi
  if [[ -z ${CXX} ]]; then export CC=`which icx`; fi
  if [[ -z ${FC} ]]; then export CXX=`which icpx`; fi
  if [[ -z ${F77} ]]; then export FC=`which ifx`; fi
  if [[ -z ${F90} ]]; then export F90=`which ifx`; fi
else
  echo "ERROR: \${COMPILER} must start with gnu, intel, ics, ips, intel-classic, PrgEnv-intel, or pgi"
  exit
fi

echo "export  CC=${CC}"
echo "export CXX=${CXX}"
echo "export  FC=${FC}"
echo "export F77=${F77}"
echo "export F90=${F90}"
echo

# Fall back to C17, since several external libraries predate the C23 default of GCC 15 and later.
if [[ -z ${MET_LIB_C_STANDARD} ]]; then
  default_cstd=$(echo __STDC_VERSION__ | ${CC} -E -xc - 2>/dev/null | tail -1 | tr -cd '0-9')
  if [[ ${default_cstd} =~ ^[0-9]+$ ]] && [[ ${default_cstd} -gt 201710 ]]; then
    MET_LIB_C_STANDARD=17
    echo "The C compiler defaults to __STDC_VERSION__ = ${default_cstd}, which is newer than C17."
  fi
fi

if [[ ! -z ${MET_LIB_C_STANDARD} && ${MET_LIB_C_STANDARD} != "none" ]]; then
  # Use the GNU dialect, which the C compiler selected by default through GCC 14.
  echo "Compiling the external libraries with -std=gnu${MET_LIB_C_STANDARD}"
  # A configure script applies "-g -O2" of its own only while CFLAGS is unset.
  if [[ -z ${CFLAGS} ]]; then CFLAGS="-g -O2"; fi
  CFLAGS="-std=gnu${MET_LIB_C_STANDARD} ${CFLAGS}"
fi

# Export so the library builds inherit them, but only when set, since empty suppresses "-g -O2".
if [[ ! -z ${CFLAGS} ]];   then export CFLAGS;   fi
if [[ ! -z ${CXXFLAGS} ]]; then export CXXFLAGS; fi
if [[ ! -z ${FFLAGS} ]];   then export FFLAGS;   fi

# CMake 4.0 dropped minimums older than 3.5; set in the environment so nested calls see it.
if [[ -z ${CMAKE_POLICY_VERSION_MINIMUM} ]]; then
  export CMAKE_POLICY_VERSION_MINIMUM=3.5
fi

echo "CFLAGS = ${CFLAGS}"
echo "CXXFLAGS = ${CXXFLAGS}"
echo "FFLAGS = ${FFLAGS}"
echo "CMAKE_POLICY_VERSION_MINIMUM = ${CMAKE_POLICY_VERSION_MINIMUM}"
echo

# Figure out what kind of OS is being used
unameOut="$(uname -s)"
case "${unameOut}" in
    Linux*)     machine=Linux;;
    Darwin*)    machine=Mac;;
    CYGWIN*)    machine=Cygwin;;
    MINGW*)     machine=MinGw;;
    *)          machine="UNKNOWN:${unameOut}"
esac

# change sed command and extension for dynamic library files
if [[ $machine == "Mac" ]]; then
    sed_inline="sed -i ''"
else
    sed_inline="sed -i''"
fi

if [[ "$(uname -m)" == "arm64" ]]; then
    dynamic_lib_ext="dylib"
else
    dynamic_lib_ext="so"
fi

# Load Python module

if [[ ${USE_MODULES} = "TRUE" ]]; then
  if [[ ! -z ${PYTHON_MODULE} ]]; then
    PYTHON_NAME=`echo $PYTHON_MODULE | cut -d'_' -f1`
    PYTHON_VERSION_NUM=`echo $PYTHON_MODULE | cut -d'_' -f2`
    echo "module load ${PYTHON_NAME}/${PYTHON_VERSION_NUM}"
    echo ${PYTHON_NAME}/${PYTHON_VERSION_NUM}
    module load ${PYTHON_NAME}/${PYTHON_VERSION_NUM}
  # Allow the user to specify the name and version of the module to load
  elif [[ ! -z ${PYTHON_NAME} && ! -z ${PYTHON_VERSION_NUM} ]]; then
    echo "module load ${PYTHON_NAME}/${PYTHON_VERSION_NUM}"
    echo ${PYTHON_NAME}/${PYTHON_VERSION_NUM}
    module load ${PYTHON_NAME}/${PYTHON_VERSION_NUM}
  fi
fi

if [[ ${MET_PYTHON}/bin/python3 ]]; then
  echo "Using python version: "
  ${MET_PYTHON}/bin/python3 --version
fi

# Compile Proj
if [[ $COMPILE_PROJ -eq 1 ]]; then


  if [[ $COMPILE_TIFF -eq 1 ]]; then
    echo
    echo "Compiling TIFF at `date`"
    mkdir -p ${LIB_DIR}/tiff
    rm -rf ${LIB_DIR}/tiff/tiff*
    tar -xzf ${TAR_DIR}/tiff*.tar.gz -C ${LIB_DIR}/tiff
    cd ${LIB_DIR}/tiff/tiff*
    echo "cd `pwd`"
    run_cmd "./configure --prefix=${LIB_DIR} > $(pwd)/tiff.configure.log 2>&1"
    run_cmd "make ${MAKE_ARGS} > $(pwd)/tiff.make.log 2>&1"
    run_cmd "make ${MAKE_ARGS} install > $(pwd)/tiff.make_install.log 2>&1"
    export TIFF_INCLUDE_DIR=${LIB_DIR}/include
    export TIFF_LIB_DIR=${LIB_DIR}/lib
  fi

  if [[ $COMPILE_SQLITE -eq 1 ]]; then
    echo
    echo "Compiling SQLITE at `date`"
    mkdir -p ${LIB_DIR}/sqlite
    rm -rf ${LIB_DIR}/sqlite/sqlite*
    tar -xf ${TAR_DIR}/sqlite*.tar.gz -C ${LIB_DIR}/sqlite > /dev/null 2>&1
    cd ${LIB_DIR}/sqlite/sqlite*
    echo "cd `pwd`"
    run_cmd "./configure --enable-shared --prefix=${LIB_DIR} > $(pwd)/sqlite.configure.log 2>&1"
    run_cmd "make ${MAKE_ARGS} > $(pwd)/sqlite.make.log 2>&1"
    run_cmd "make ${MAKE_ARGS} install > $(pwd)/sqlite.make_install.log 2>&1"
    export SQLITE_INCLUDE_DIR=${LIB_DIR}/include
    export SQLITE_LIB_DIR=${LIB_DIR}/lib
  fi

  echo
  echo "Compiling PROJ at `date`"
  echo "cmake version `cmake --version`"
  mkdir -p ${LIB_DIR}/proj
  rm -rf ${LIB_DIR}/proj/proj*
  tar -xf ${TAR_DIR}/proj-*.tar.gz -C ${LIB_DIR}/proj  
  cd ${LIB_DIR}/proj/proj*
  echo "cd `pwd`"
  export PATH=${LIB_DIR}/bin:${PATH}
  run_cmd "mkdir build; cd build"

  tiff_arg=""
  # add tiff library and include arguments if necessary
  if [[ ! -z "$TIFF_LIB_DIR" ]]; then
    tiff_arg+="-DTIFF_LIBRARY_RELEASE=${TIFF_LIB_DIR}/libtiff.${dynamic_lib_ext}"
  fi
  if [[ ! -z "$TIFF_INCLUDE_DIR" ]]; then
    tiff_arg+=" -DTIFF_INCLUDE_DIR=${TIFF_INCLUDE_DIR}"
  fi
  if [[ ! -z "$TIFF_LIB_DIR" ]]; then
    tiff_arg+=" -DTIFF_LIBRARY=${TIFF_LIB_DIR}/libtiff.${dynamic_lib_ext}"
  fi

  # MET runs no PROJ tests and makes no PROJ calls, so skip GoogleTest, curl, and projsync.
  cmd="cmake -DCMAKE_INSTALL_PREFIX=${LIB_DIR} -DBUILD_TESTING=OFF -DENABLE_CURL=OFF -DBUILD_PROJSYNC=OFF -DCMAKE_CXX_FLAGS='-include cstdint' -DSQLITE3_INCLUDE_DIR=${SQLITE_INCLUDE_DIR} -DSQLITE3_LIBRARY=${SQLITE_LIB_DIR}/libsqlite3.${dynamic_lib_ext} ${tiff_arg} .. > $(pwd)/proj.cmake.log 2>&1"
  run_cmd ${cmd}
  run_cmd "cmake --build . > $(pwd)/proj.cmake_build.log 2>&1"
  run_cmd "cmake --build . --target install > $(pwd)/proj.cmake_install.log 2>&1"

fi

# Compile GSL
if [[ $COMPILE_GSL -eq 1 ]]; then

  if [[ ${COMPILER_FAMILY} = "pgi" ]]; then
    vrs="1.11"
  else
    vrs="2.7.1"
  fi

  echo
  echo "Compiling GSL at `date`"
  mkdir -p ${LIB_DIR}/gsl
  rm -rf ${LIB_DIR}/gsl/gsl*
  tar -xf ${TAR_DIR}/gsl-${vrs}.tar.gz -C ${LIB_DIR}/gsl
  cd ${LIB_DIR}/gsl/gsl*
  echo "cd `pwd`"
  run_cmd "./configure --prefix=${LIB_DIR} > $(pwd)/gsl.configure.log 2>&1"
  run_cmd "make ${MAKE_ARGS} > $(pwd)/gsl.make.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/gsl.make_install.log 2>&1"
fi

# Compile BUFRLIB
if [[ $COMPILE_BUFRLIB -eq 1 ]]; then

  echo
  echo "Compiling bufrlib at `date`"
  mkdir -p ${LIB_DIR}/bufrlib
  rm -rf ${LIB_DIR}/bufrlib/NCEPLIBS-bufr-*
  tar -xf ${TAR_DIR}/bufr_*.tar.gz -C ${LIB_DIR}/bufrlib
  dir=(${LIB_DIR}/bufrlib/NCEPLIBS-bufr-*)
  export SOURCE_DIR=${dir[0]}
  cd $SOURCE_DIR
  echo "cd `pwd`"
  patch_bufrlib_gfortran ${SOURCE_DIR}
  run_cmd "mkdir build"
  export BUILD_DIR=${SOURCE_DIR}/build
  run_cmd "cmake -H${SOURCE_DIR} -B${BUILD_DIR} -DCMAKE_INSTALL_PREFIX=${LIB_DIR} -DCMAKE_BUILD_TYPE=Debug -DBUILD_UTILS=OFF > $(pwd)/bufr.cmake.log 2>&1"
  run_cmd "cd ${BUILD_DIR}"
  run_cmd "make ${MAKE_ARGS} > $(pwd)/bufr.make.log 2>&1"
  run_cmd "ctest > $(pwd)/bufr.ctest.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/bufr.make_install.log 2>&1"
fi


# Compile ZLIB
if [[ $COMPILE_ZLIB -eq 1 ]]; then
  echo
  echo "Compiling ZLIB at `date`"
  mkdir -p ${LIB_DIR}/zlib
  rm -rf ${LIB_DIR}/zlib/zlib*
  tar -xzf ${TAR_DIR}/zlib*.tar.gz -C ${LIB_DIR}/zlib
  cd ${LIB_DIR}/zlib/zlib*
  echo "cd `pwd`"
  run_cmd "./configure --prefix=${LIB_DIR} > $(pwd)/zlib.configure.log 2>&1"
  run_cmd "make ${MAKE_ARGS} > $(pwd)/zlib.make.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/zlib.make_install.log 2>&1"

  # GPM: why is this removed? Could we add a comment to
  # describe why this is needed?
  run_cmd "rm ${LIB_DIR}/lib/libz.a"
fi

# Compile LIBPNG
if [[ $COMPILE_LIBPNG -eq 1 && $HOST != ys* ]]; then
  echo
  echo "Compiling LIBPNG at `date`"
  mkdir -p ${LIB_DIR}/libpng
  rm -rf ${LIB_DIR}/libpng/libpng*
  tar -xzf ${TAR_DIR}/libpng*.tar.gz -C ${LIB_DIR}/libpng
  cd ${LIB_DIR}/libpng/libpng*
  echo "cd `pwd`"
  run_cmd "./configure --prefix=${LIB_DIR} LDFLAGS=-L${LIB_DIR}/lib CPPFLAGS=-I${LIB_DIR}/include > $(pwd)/libpng.configure.log 2>&1"
  run_cmd "make ${MAKE_ARGS} > $(pwd)/libpng.make.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/libpng.make_install.log 2>&1"
fi

# Compile LIBAEC
if [[ $COMPILE_LIBAEC -eq 1 ]]; then
  echo
  echo "Compiling LIBAEC at `date`"
  mkdir -p ${LIB_DIR}/libaec
  rm -rf ${LIB_DIR}/libaec/libaec*
  tar -xzf ${TAR_DIR}/libaec*.tar.gz -C ${LIB_DIR}/libaec
  cd ${LIB_DIR}/libaec/libaec*  
  export CPPFLAGS="-I${LIB_DIR}/include"
  dir=(${LIB_DIR}/libaec/libaec-*)
  export SOURCE_DIR=${dir[0]}
  echo "cd `pwd`"
  export BUILD_DIR=$SOURCE_DIR/build
  run_cmd "mkdir ${BUILD_DIR}; cd ${BUILD_DIR}"
  run_cmd "cmake -DCMAKE_INSTALL_PREFIX=${LIB_DIR} -DCMAKE_PREFIX_PATH=${LIB_DIR} .. > $(pwd)/libaec.cmake.log 2>&1"
  run_cmd "make ${MAKE_ARGS} > $(pwd)/libaec.make.log 2>&1"
  run_cmd "make ${MAKE_ARGS} test > $(pwd)/libaec.make_test.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/libaec.make_install.log 2>&1"
  
fi

# Compile JASPER
if [[ $COMPILE_JASPER -eq 1 ]]; then

  echo
  echo "Compiling JASPER at `date`"
  mkdir -p ${LIB_DIR}/jasper
  rm -rf ${LIB_DIR}/jasper/jasper*
  tar -xf ${TAR_DIR}/jasper-*.tar.gz -C ${LIB_DIR}/jasper
  cd ${LIB_DIR}/jasper/jasper-version-*
  export CPPFLAGS="-I${LIB_DIR}/include"
  dir=(${LIB_DIR}/jasper/jasper-version-*)
  export SOURCE_DIR=${dir[0]}
  echo "cd `pwd`"
  export BUILD_DIR=$SOURCE_DIR/build
  status=0
  run_cmd "mkdir ${BUILD_DIR}; cd ${BUILD_DIR}"
  # Run cmake and make separately so a configure failure is not reported as a missing target.
  run_cmd "cmake -G \"Unix Makefiles\" -H${SOURCE_DIR} -B${BUILD_DIR} -DCMAKE_INSTALL_PREFIX=${LIB_DIR} -DJAS_ENABLE_DOC=false > $(pwd)/jasper.cmake.log 2>&1"
  run_cmd "cd ${BUILD_DIR}"
  run_cmd_no_exit "make clean all > $(pwd)/jasper.make.log 2>&1"
  status=$?
  # Retry linking against GLUT explicitly, which the jiv viewer may need.
  if [[ "$status" -ne 0 ]]; then
    run_cmd "cmake -G \"Unix Makefiles\" -H${SOURCE_DIR} -B${BUILD_DIR} -DCMAKE_INSTALL_PREFIX=${LIB_DIR} -DJAS_ENABLE_DOC=false -DCMAKE_EXE_LINKER_FLAGS=\"-lglut\" > $(pwd)/jasper.cmake.log 2>&1" 
    run_cmd "cd ${BUILD_DIR}"
    run_cmd "make clean all > $(pwd)/jasper.make.log 2>&1" 
  fi
  # Commented out due to “which: no opj2_compress in …” error, which causes one of four tests to fail
  # This is a known problem, so skipping tests for now: https://github.com/AAROC/CODE-RADE/issues/36#issuecomment-359744351
  #run_cmd "make ${MAKE_ARGS} test > $(pwd)/jasper.make_test.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/jasper.make_install.log 2>&1"
fi

# Compile JPEG
if [[ $COMPILE_JPEG -eq 1 ]]; then

  vrs="9e"

  echo
  echo "Compiling JPEG at `date`"
  mkdir -p ${LIB_DIR}/jpeg
  rm -rf ${LIB_DIR}/jpeg/jpeg*
  tar -xf ${TAR_DIR}/jpegsrc.v${vrs}.tar.gz -C ${LIB_DIR}/jpeg
  cd ${LIB_DIR}/jpeg/jpeg-${vrs}
  echo "cd `pwd`"
  run_cmd "./configure --prefix=${LIB_DIR} LDFLAGS=-L${LIB_DIR}/lib CPPFLAGS=-I${LIB_DIR}/include > $(pwd)/libjpeg.configure.log 2>&1"
  run_cmd "make ${MAKE_ARGS} > $(pwd)/libjpeg.make.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/libjpeg.make_install.log 2>&1"
fi


# Compile G2CLIB
if [[ $COMPILE_G2CLIB -eq 1 ]]; then

  echo
  echo "Compiling G2CLIB at `date`"
  mkdir -p ${LIB_DIR}/g2clib
  rm -rf ${LIB_DIR}/g2clib/NCEP*
  tar -xf ${TAR_DIR}/g2clib-*.tar.gz -C ${LIB_DIR}/g2clib
  cd ${LIB_DIR}/g2clib/NCEP*
  echo "cd `pwd`"
  patch_g2c_aec_3byte $(pwd)
  run_cmd "mkdir build; cd build"
  run_cmd "cmake -DUSE_AEC=YES -DCMAKE_INSTALL_PREFIX=${LIB_DIR} -DCMAKE_PREFIX_PATH=${LIB_DIR} .. > $(pwd)/g2c.cmake.log 2>&1"
  run_cmd "make ${MAKE_ARGS} > $(pwd)/g2c.make.log 2>&1"
  run_cmd "make ${MAKE_ARGS} test > $(pwd)/g2c.make_test.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/g2c.make_install.log 2>&1"
fi

# Compile ECKIT
if  [[ $COMPILE_ECKIT -eq 1 ]]; then

  # Need to obtain ecbuild before installing eckit

  if [[ ! -z ${MET_CXX_STANDARD} && ${MET_CXX_STANDARD} -le 14 ]]; then
      vrs="3.5.0"
  elif [[ -z ${MET_CXX_STANDARD} ]]; then
      vrs="3.7.0"
  fi
    
  echo  
  echo "Compiling ECBUILD at `date`"
  mkdir -p ${LIB_DIR}/ecbuild
  rm -rf ${LIB_DIR}/ecbuild/ecbuild*
  tar -xf ${TAR_DIR}/ecbuild-${vrs}.tar.gz -C ${LIB_DIR}/ecbuild
  cd ${LIB_DIR}/ecbuild/ecbuild*
  echo "cd `pwd`"
  run_cmd "mkdir build; cd build"
  run_cmd "cmake ../ -DCMAKE_INSTALL_PREFIX=${LIB_DIR} > $(pwd)/ecbuild.cmake.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/ecbuild.make_install.log 2>&1"

  if [[ ! -z ${MET_CXX_STANDARD} && ${MET_CXX_STANDARD} -le 14 ]]; then
      vrs="1.20.2"
  elif [[ -z ${MET_CXX_STANDARD} ]]; then
      vrs="1.28.3"
  fi
      
  echo
  echo "Compiling ECKIT at `date`"
  mkdir -p ${LIB_DIR}/eckit
  rm -rf ${LIB_DIR}/eckit/eckit*
  tar -xf ${TAR_DIR}/eckit-${vrs}.tar.gz -C ${LIB_DIR}/eckit
  cd ${LIB_DIR}/eckit/eckit*
  echo "cd `pwd`"
  run_cmd "mkdir build; cd build"
  run_cmd "cmake ../ -DCMAKE_INSTALL_PREFIX=${LIB_DIR} -DCMAKE_PREFIX_PATH=${LIB_DIR} > $(pwd)/eckit.cmake.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/eckit.make_install.log 2>&1"

fi

# Compile ATLAS
if [[ $COMPILE_ATLAS -eq 1 ]]; then

  if [[ ! -z ${MET_CXX_STANDARD} && ${MET_CXX_STANDARD} -le 14 ]]; then  
      vrs="0.30.0"
  elif [[ -z ${MET_CXX_STANDARD} ]]; then
      vrs="0.44.1"
  fi

  echo
  echo "Compiling ATLAS at `date`"
  mkdir -p ${LIB_DIR}/atlas
  rm -rf ${LIB_DIR}/atlas/atlas*
  tar -xf ${TAR_DIR}/atlas-${vrs}.tar.gz -C ${LIB_DIR}/atlas
  cd ${LIB_DIR}/atlas/atlas*
  echo "cd `pwd`"
  run_cmd "mkdir build; cd build"
  run_cmd "cmake ../ -DCMAKE_INSTALL_PREFIX=${LIB_DIR} -DCMAKE_PREFIX_PATH=${LIB_DIR} -DENABLE_TESSELATION=OFF > $(pwd)/atlas.cmake.log 2>&1"
  run_cmd "make ${MAKE_ARGS} > $(pwd)/atlas.make.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/atlas.make_install.log 2>&1"

fi

# Compile HDF
# Depends on jpeg
# Edit 'mfhdf/hdiff/Makefile' as follows:
#  From: LIBS = -ljpeg -lz
#  To: LIBS = -ljpeg -lz -lm
if [[ $COMPILE_HDF -eq 1 ]]; then
  echo
  echo "Compiling HDF at `date`"
  mkdir -p ${LIB_DIR}/hdf
  rm -rf ${LIB_DIR}/hdf/HDF*
  tar -xf ${TAR_DIR}/HDF4.2*.tar.gz -C ${LIB_DIR}/hdf
  cd ${LIB_DIR}/hdf/HDF*
  echo "cd `pwd`"
  export FLIBS="-lm -ltirpc"
  export LD_LIBRARY_PATH=${LIB_DIR}/lib:${LD_LIBRARY_PATH}
  run_cmd "./configure --prefix=${LIB_DIR} --disable-netcdf --with-jpeg=${LIB_DIR} --with-zlib=${LIB_DIR} CPPFLAGS=-I/usr/include/tirpc LIBS='-lm -ltirpc' > $(pwd)/hdf4.configure.log 2>&1"
  if [[ ${COMPILER_MAJOR_VERSION} -ge 10 ]]; then
    cat hdf/src/Makefile | \
      sed 's/FFLAGS =  -O2/FFLAGS = -w -fallow-argument-mismatch -O2/g' \
      > Makefile_new
  elif [[ ${COMPILER_MAJOR_VERSION} -lt 10 ]]; then
    cat hdf/src/Makefile | \
      sed 's/FFLAGS =  -O2/FFLAGS = -w -Wno-argument-mismatch -O2/g' \
      > Makefile_new
  fi
  mv Makefile_new hdf/src/Makefile
  run_cmd "make ${MAKE_ARGS} > $(pwd)/hdf4.make.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/hdf4.make_install.log 2>&1"
  unset FLIBS
fi

# Compile HDFEOS
# Depends on HDF
if [[ $COMPILE_HDFEOS -eq 1 ]]; then
  echo
  echo "Compiling HDFEOS at `date`"
  mkdir -p ${LIB_DIR}/hdfeos
  rm -rf ${LIB_DIR}/hdfeos/HDF-EOS*
  tar -xzf ${TAR_DIR}/HDF-EOS*.tar.* -C ${LIB_DIR}/hdfeos
  cd ${LIB_DIR}/hdfeos/hdfeos
  echo "cd `pwd`"
  run_cmd "./configure --prefix=${LIB_DIR} --with-hdf4=${LIB_DIR} --with-jpeg=${LIB_DIR} > $(pwd)/hdf-eos.configure.log 2>&1"
  run_cmd "make ${MAKE_ARGS} > $(pwd)/hed-eos.make.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/hsf-eos.make_install.log 2>&1"

  cp include/*.h ${LIB_DIR}/include/
fi

# Compile NetCDF
if [[ $COMPILE_NETCDF -eq 1 ]]; then
    
  echo
  echo "Compiling HDF5 at `date`"
  mkdir -p ${LIB_DIR}/hdf5
  ls ${LIB_DIR}
  rm -rf ${LIB_DIR}/hdf5/hdf5*
  ls ${LIB_DIR}/hdf5
  tar -xzf ${TAR_DIR}/hdf5*.tar.gz -C ${LIB_DIR}/hdf5
  ls ${LIB_DIR}/hdf5
  dir=(${LIB_DIR}/hdf5/hdf5*)
  export SOURCE_DIR=${dir[0]}
  cd $SOURCE_DIR
  echo "cd $SOURCE_DIR"
  run_cmd "./configure --prefix=${LIB_DIR} --with-zlib=${LIB_Z} --enable-hl --enable-shared CFLAGS=\"-fPIC ${CFLAGS}\" CXXFLAGS=\"-fPIC ${CXXFLAGS}\" FFLAGS=\"-fPIC ${FFLAGS}\" LDFLAGS=-L${LIB_DIR}/lib:${LIB_Z} CPPFLAGS=-I${LIB_DIR}/include > $(pwd)/hdf5.configure.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/hdf5.make_install.log 2>&1"

  echo
  echo "Compiling NetCDF-C at `date`"
  mkdir -p ${LIB_DIR}/netcdf
  rm -rf ${LIB_DIR}/netcdf/netcdf*
  tar -xzf ${TAR_DIR}/netcdf-c-4*.tar.gz -C ${LIB_DIR}/netcdf > /dev/null 2>&1 || unzip ${TAR_DIR}/netcdf-c-4*.zip -d ${LIB_DIR}/netcdf
  dir=(${LIB_DIR}/netcdf/netcdf-c*)
  export SOURCE_DIR=${dir[0]}
  cd $SOURCE_DIR
  export FC=''
  export F90=''
  echo "cd $SOURCE_DIR"
  if [[ ${COMPILER_FAMILY} == *intel* ]] && [[ ${CC} == *icx* ]]; then
      run_cmd "./configure --prefix=${LIB_DIR} --enable-netcdf-4 --enable-shared --disable-dap --disable-libxml2 CFLAGS=\"-fPIC -fp-model=precise -fno-fast-math ${CFLAGS}\" LDFLAGS=\"-L${LIB_DIR}/lib -Wl,-rpath,${LIB_DIR}/lib\" CPPFLAGS=-I${LIB_DIR}/include --enable-logging LIBS=\"-lhdf5_hl -lhdf5 -lz\" > $(pwd)/netcdf-c.configure.log 2>&1"
  else
      run_cmd "./configure --prefix=${LIB_DIR} --enable-netcdf-4 --enable-shared --disable-dap --disable-libxml2 CFLAGS=\"-fPIC ${CFLAGS}\" CXXFLAGS=\"-fPIC ${CXXFLAGS}\" LDFLAGS=-L${LIB_DIR}/lib CPPFLAGS=-I${LIB_DIR}/include --enable-logging LIBS=\"-lhdf5_hl -lhdf5 -lz\" > $(pwd)/netcdf-c.configure.log 2>&1"
  fi
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/netcdf-c.make_install.log 2>&1"
  
  echo
  echo "Compiling NetCDF-CXX at `date`"
  tar -xzf ${TAR_DIR}/netcdf-cxx*.tar.gz -C ${LIB_DIR}/netcdf
  dir=(${LIB_DIR}/netcdf/netcdf-cxx*)
  export SOURCE_DIR=${dir[0]}
  cd $SOURCE_DIR
  echo "cd $SOURCE_DIR"
  configure_lib_args=""
  if [[ $machine == "Mac" ]]; then
    configure_lib_args="-lnetcdf -lhdf5_hl -lhdf5 -lz"
  fi
  run_cmd "./configure --prefix=${LIB_DIR} LDFLAGS=-L${LIB_DIR}/lib CPPFLAGS=-I${LIB_DIR}/include LIBS=\"${LIBS} ${configure_lib_args}\" > $(pwd)/netcdf-cxx.configure.log 2>&1"
  run_cmd "make ${MAKE_ARGS} install > $(pwd)/netcdf-cxx.make_install.log 2>&1"
fi

# Compile MET
if [[ $COMPILE_MET -eq 0 ]]; then
  echo Skipping MET compilation
  echo "Finished compiling at `date`"
  exit 0
fi

echo
echo "Compiling MET at `date`"
# If using source from a tar file remove everything and unpack the tar file
# FALSE = compiling from github repo and we don't want to overwrite the files
if [[ ${USE_MET_TAR_FILE} = "TRUE" ]]; then
  rm -rf ${MET_DIR}/MET*
  tar -xzf ${MET_TARBALL} -C ${MET_DIR}
fi
cd ${MET_DIR}/MET*

if [[ -z ${MET_BUFRLIB} ]]; then
  export MET_BUFRLIB=${LIB_DIR}/lib
  export BUFRLIB_NAME=-lbufr_4
fi

if [[ -z ${MET_GRIB2CLIB} ]]; then
  export MET_GRIB2CLIB=${LIB_DIR}/lib
  export MET_GRIB2CINC=${LIB_DIR}/include
  export LIB_JASPER=${LIB_DIR}/lib
  export LIB_LIBAEC=${LIB_DIR}/lib
  export LIB_LIBPNG=${LIB_DIR}/lib
  export LIB_Z=${LIB_DIR}/lib
  export GRIB2CLIB_NAME=-lg2c
fi

if [[ -z ${MET_NETCDF} ]]; then
  export MET_NETCDF=${LIB_DIR}
  export MET_HDF5=${LIB_DIR}
fi

if [[ -z ${MET_GSL} ]]; then
  export MET_GSL=${LIB_DIR}
fi

if [[ -z ${MET_PROJ} ]]; then
  export MET_PROJ=${LIB_DIR}
fi

if [[ ! -z ${MET_PYTHON_CC} || ! -z ${MET_PYTHON_LD} ]]; then
  export MET_PYTHON_BIN_EXE=${MET_PYTHON_BIN_EXE:=${MET_PYTHON}/bin/python3}
  export MET_PYTHON_LD
  export MET_PYTHON_CC
fi

if [[ ${COMPILER_FAMILY} == *intel* ]] && [[ ${CC} == *icx* ]]; then
    CFLAGS="-fp-model=precise -fno-fast-math"
    CXXFLAGS="-fp-model=precise -fno-fast-math"
fi

# add flags to user-defined LDFLAGS for MacOS
if [[ $machine != "Mac" ]]; then
  LDFLAGS="${LDFLAGS} -Wl,--disable-new-dtags"
fi

# https://www.gnu.org/software/bash/manual/html_node/Shell-Parameter-Expansion.html
# ${parameter:+word}
# If parameter is null or unset, nothing is substituted, otherwise the expansion of word is substituted.

# add LIB_DIR/lib and LIB_DIR/lib64 to rpath and -L
LDFLAGS="${LDFLAGS} -Wl,-rpath,${LIB_DIR}/lib -L${LIB_DIR}/lib  -Wl,-rpath,${LIB_DIR}/lib64 -L${LIB_DIR}/lib64"

# if variables are set, add <VALUE>/lib to rpath and -L
for x in $MET_GSL $MET_HDF $MET_HDF5 $MET_NETCDF; do
    arg="${x:+-Wl,-rpath,$x/lib -L$x/lib}"
    if [[ "$LDFLAGS" != *"$arg"* ]]; then
      LDFLAGS+=" $arg"
    fi
done

# if variables are set, add <VALUE>/lib64 to rpath and -L
for x in $MET_ATLAS $MET_BUFR $MET_ECKIT $MET_GRIB2C $MET_PROJ $LIB_JASPER; do
    arg="${x:+-Wl,-rpath,$x/lib64 -L$x/lib64}"
    if [[ "$LDFLAGS" != *"$arg"* ]]; then
      LDFLAGS+=" $arg"
    fi
done
	
# if variables are set, add <VALUE> to rpath and -L
for x in $MET_ATLASLIB $MET_BUFRLIB $MET_ECKITLIB $MET_GRIB2CLIB $MET_GSLLIB $MET_HDF5LIB $MET_HDFLIB $MET_NETCDFLIB $MET_PROJLIB $MET_PYTHON_LIB $LIB_JASPER $LIB_LIBAEC $LIB_LIBPNG $LIB_Z $ADDTL_DIR; do
    arg="${x:+-Wl,-rpath,$x -L$x}"
    if [[ "$LDFLAGS" != *"$arg"* ]]; then
      LDFLAGS+=" $arg"
    fi
done

export LDFLAGS
export CFLAGS
export CXXFLAGS

export LIBS="${LIBS} -lhdf5_hl -lhdf5 -lz"

echo "MET Configuration settings..."
printenv | egrep "^MET_" | sed -r 's/^/export /g'
echo "LDFLAGS = ${LDFLAGS}"
echo "CFLAGS = ${CFLAGS}"
echo "CXXFLAGS = ${CXXFLAGS}"

# Decide which optional components to build
ENABLE_UGRID=FALSE
if [[ ( ! -z $MET_ECKIT && ! -z $MET_ATLAS ) || \
      ( ! -z $MET_ATLASINC && ! -z $MET_ATLASLIB && ! -z $MET_ECKIT ) || \
      ( ! -z $MET_ECKITINC && ! -z $MET_ECKITLIB && ! -z $MET_ATLAS ) || \
      ( ! -z $MET_ATLASINC && ! -z $MET_ATLASLIB && ! -z $MET_ECKITINC && ! -z $MET_ECKITLIB ) ]]; then
  ENABLE_UGRID=TRUE
fi

ENABLE_HDF=FALSE
if [[ ( ! -z $MET_HDF && ! -z $MET_HDFEOS ) || \
      ( ! -z $MET_HDFEOSINC && ! -z $MET_HDFEOSLIB && ! -z $MET_HDF ) || \
      ( ! -z $MET_HDFINC && ! -z $MET_HDFLIB && ! -z $MET_HDFEOS ) || \
      ( ! -z $MET_HDFEOSINC && ! -z $MET_HDFEOSLIB && ! -z $MET_HDFINC && ! -z $MET_HDFLIB ) ]]; then
  ENABLE_HDF=TRUE
fi

ENABLE_PYTHON=FALSE
if [[ ! -z ${MET_PYTHON_CC} || ! -z ${MET_PYTHON_LD} ]]; then
  ENABLE_PYTHON=TRUE
fi

echo "cd `pwd`"

# MET is built with CMake unless USE_CMAKE=FALSE, which selects the
# deprecated configure and make build. CMake reads the same MET_*,
# *LIB_NAME, LIB_* and LDFLAGS environment variables set above.
if [[ $(echo ${USE_CMAKE:-TRUE} | tr a-z A-Z) != "FALSE" ]]; then

  CMAKE_BUILD_DIR=$(pwd)/build_cmake

  cmake_cmd="cmake -S . -B ${CMAKE_BUILD_DIR}"
  cmake_cmd="${cmake_cmd} -DCMAKE_INSTALL_PREFIX=${MET_INSTALL_DIR}"
  cmake_cmd="${cmake_cmd} -DCMAKE_INSTALL_BINDIR=${BIN_DIR_PATH}"
  cmake_cmd="${cmake_cmd} -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE:-RelWithDebInfo}"
  cmake_cmd="${cmake_cmd} -DMET_ENABLE_GRIB2=ON"

  # configure adds LIBS to every link line
  cmake_cmd="${cmake_cmd} -DCMAKE_CXX_STANDARD_LIBRARIES=\"${LIBS}\""

  [[ ${ENABLE_UGRID}  == "TRUE" ]] && cmake_cmd="${cmake_cmd} -DMET_ENABLE_UGRID=ON"
  [[ ${ENABLE_HDF}    == "TRUE" ]] && cmake_cmd="${cmake_cmd} -DMET_ENABLE_MODIS=ON -DMET_ENABLE_LIDAR2NC=ON"
  [[ ${ENABLE_PYTHON} == "TRUE" ]] && cmake_cmd="${cmake_cmd} -DMET_ENABLE_PYTHON=ON"
  [[ -n "$DISABLE_OPENMP" ]]       && cmake_cmd="${cmake_cmd} -DMET_ENABLE_OPENMP=OFF"

  # The FFLAGS=-lpgf90 that configure needs with PGI is not passed: CMake
  # adds the Fortran runtime libraries itself when linking Fortran objects.

  run_cmd "rm -rf ${CMAKE_BUILD_DIR}"
  run_cmd "${cmake_cmd} > $(pwd)/cmake.configure.log 2>&1"
  run_cmd "cmake --build ${CMAKE_BUILD_DIR} -- ${MAKE_ARGS} > $(pwd)/met.cmake_build.log 2>&1"
  run_cmd "cmake --install ${CMAKE_BUILD_DIR} > $(pwd)/met.cmake_install.log 2>&1"

  # Run the same tests as "make test", using the installed tools
  run_cmd "make -C scripts MET_BIN_DIR=${BIN_DIR_PATH} MET_CONFIG_H=${CMAKE_BUILD_DIR}/include/config.h > $(pwd)/met.make_test.log 2>&1"

else

  echo "WARNING: The configure and make build (USE_CMAKE=FALSE) is deprecated and will be removed in a future release."

  export OPT_ARGS=''

  if [[ $COMPILER_FAMILY == "pgi" ]]; then
    OPT_ARGS+=" FFLAGS=-lpgf90"
  fi

  if [[ -n "$DISABLE_OPENMP" ]]; then
    OPT_ARGS+=" --disable-openmp"
  fi

  export OPT_ARGS

  configure_cmd="./configure --prefix=${MET_INSTALL_DIR} --bindir=${BIN_DIR_PATH}"
  configure_cmd="${configure_cmd} BUFRLIB_NAME=${BUFRLIB_NAME}"
  configure_cmd="${configure_cmd} GRIB2CLIB_NAME=${GRIB2CLIB_NAME} --enable-grib2"

  [[ ${ENABLE_UGRID}  == "TRUE" ]] && configure_cmd="${configure_cmd} --enable-ugrid"
  [[ ${ENABLE_HDF}    == "TRUE" ]] && configure_cmd="${configure_cmd} --enable-modis --enable-lidar2nc"
  [[ ${ENABLE_PYTHON} == "TRUE" ]] && configure_cmd="${configure_cmd} --enable-python"

  configure_cmd="${configure_cmd} ${OPT_ARGS}"

  run_cmd "${configure_cmd} > $(pwd)/configure.log 2>&1"
  run_cmd "make ${MAKE_ARGS} > $(pwd)/met.make.log 2>&1"
  run_cmd "make install > $(pwd)/met.make_install.log 2>&1"
  run_cmd "make test > $(pwd)/met.make_test.log 2>&1"

fi

echo "Finished compiling at `date`"
