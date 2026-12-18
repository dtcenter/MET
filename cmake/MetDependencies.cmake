# Locate MET's external dependencies and expose each as an imported target.
#
# Search locations follow the same conventions as configure: for a library
# XXX, set MET_XXX (a prefix with include/ and lib/ below it), or MET_XXXINC
# and MET_XXXLIB separately. Each may be given as a CMake cache variable
# (-DMET_NETCDF=/path) or as an environment variable, so an environment set
# up for ./configure, such as the one compile_MET_all.sh writes, works
# unchanged. CMAKE_PREFIX_PATH is searched as well.
#
# Targets defined here:
#   MET::netcdf   netCDF-C++4 and netCDF-C
#   MET::gsl      GSL and its CBLAS
#   MET::bufr     NCEP BUFR library (pb2nc)
#   MET::g2c      NCEP g2c with jasper, png and zlib (MET_ENABLE_GRIB2)
#   MET::atlas    ECMWF Atlas and ecKit (MET_ENABLE_UGRID)
#   MET::hdf4     HDF4 (MET_ENABLE_LIDAR2NC, MET_ENABLE_MODIS)
#   MET::hdfeos   HDF-EOS2 (MET_ENABLE_MODIS)
#   Python3::Python, ZLIB::ZLIB, OpenMP::OpenMP_CXX from the CMake modules

include_guard(GLOBAL)

# configure finds libraries that have no MET_* variable, such as jasper and
# png, through the -L and -I flags in LDFLAGS and CPPFLAGS, which
# compile_MET_all.sh builds from LIB_JASPER, LIB_LIBPNG, LIB_LIBAEC and LIB_Z
# (documented as LIB_PNG and LIB_AEC, so both spellings are read).
# Search the same directories, after each dependency's own MET_* locations.
set(_met_flag_lib_hints "")
set(_met_flag_inc_hints "")
foreach(var LIB_JASPER LIB_LIBPNG LIB_PNG LIB_LIBAEC LIB_AEC LIB_Z)
  if(NOT DEFINED ${var} AND DEFINED ENV{${var}})
    set(${var} "$ENV{${var}}")
  endif()
  if(${var})
    list(APPEND _met_flag_lib_hints "${${var}}")
  endif()
endforeach()
separate_arguments(_met_flags UNIX_COMMAND "$ENV{LDFLAGS}")
foreach(flag IN LISTS _met_flags)
  if(flag MATCHES "^-L(.+)$")
    list(APPEND _met_flag_lib_hints "${CMAKE_MATCH_1}")
  endif()
endforeach()
separate_arguments(_met_flags UNIX_COMMAND "$ENV{CPPFLAGS} $ENV{CXXFLAGS}")
foreach(flag IN LISTS _met_flags)
  if(flag MATCHES "^-I(.+)$")
    list(APPEND _met_flag_inc_hints "${CMAKE_MATCH_1}")
  endif()
endforeach()
list(REMOVE_DUPLICATES _met_flag_lib_hints)
list(REMOVE_DUPLICATES _met_flag_inc_hints)

# Turn MET_<NAME>, MET_<NAME>INC and MET_<NAME>LIB into include and library
# hint lists, reading the environment when no cache variable is set.
function(_met_dep_hints name)
  foreach(suffix "" INC LIB)
    set(var MET_${name}${suffix})
    if(NOT DEFINED ${var} AND DEFINED ENV{${var}})
      set(${var} "$ENV{${var}}")
    endif()
  endforeach()
  set(inc "")
  set(lib "")
  if(MET_${name}INC)
    list(APPEND inc "${MET_${name}INC}")
  endif()
  if(MET_${name}LIB)
    list(APPEND lib "${MET_${name}LIB}")
  endif()
  if(MET_${name})
    list(APPEND inc "${MET_${name}}/include")
    list(APPEND lib "${MET_${name}}/lib" "${MET_${name}}/lib64")
  endif()
  set(_met_inc_hints "${inc}" PARENT_SCOPE)
  set(_met_lib_hints "${lib}" PARENT_SCOPE)
endfunction()

# met_find_dependency(<target> <MET name>
#                     [HEADER <file>] LIBRARIES <name|alt1|alt2> ...
#                     [INTERFACE <other targets>...]
#                     [ALSO_SEARCH <other MET names>...])
#
# Finds each library (the first of any "|"-separated alternatives that is
# found), plus HEADER if given, and creates the INTERFACE IMPORTED target.
# ALSO_SEARCH adds the MET_<name> locations of other dependencies as hints.
function(met_find_dependency target name)
  cmake_parse_arguments(ARG "" "HEADER" "LIBRARIES;INTERFACE;ALSO_SEARCH" ${ARGN})
  if(TARGET ${target})
    return()
  endif()
  set(inc_hints "")
  set(lib_hints "")
  foreach(n IN ITEMS ${name} ${ARG_ALSO_SEARCH})
    _met_dep_hints(${n})
    list(APPEND inc_hints ${_met_inc_hints})
    list(APPEND lib_hints ${_met_lib_hints})
  endforeach()
  list(APPEND inc_hints ${_met_flag_inc_hints})
  list(APPEND lib_hints ${_met_flag_lib_hints})
  string(MAKE_C_IDENTIFIER "${target}" id)
  set(libs "")
  foreach(alts IN LISTS ARG_LIBRARIES)
    string(REPLACE "|" ";" alts "${alts}")
    list(GET alts 0 first)
    set(cache_var MET_${id}_${first}_LIBRARY)
    find_library(${cache_var} NAMES ${alts} HINTS ${lib_hints})
    if(NOT ${cache_var})
      if(first STREQUAL "jasper")
        set(how "Set LIB_JASPER to its lib directory")
      elseif(first STREQUAL "png")
        set(how "Set LIB_LIBPNG to its lib directory")
      else()
        set(how "Set MET_${name} or MET_${name}LIB")
      endif()
      message(FATAL_ERROR "${target}: could not find library ${alts}. "
              "${how} (environment or -D), or add -L<dir> to LDFLAGS.")
    endif()
    list(APPEND libs "${${cache_var}}")
  endforeach()
  set(incs "")
  if(ARG_HEADER)
    find_path(MET_${id}_INCLUDE_DIR NAMES ${ARG_HEADER} HINTS ${inc_hints})
    if(NOT MET_${id}_INCLUDE_DIR)
      message(FATAL_ERROR "${target}: could not find ${ARG_HEADER}. "
              "Set MET_${name} or MET_${name}INC (environment or -D).")
    endif()
    set(incs "${MET_${id}_INCLUDE_DIR}")
  endif()
  add_library(${target} INTERFACE IMPORTED GLOBAL)
  set_target_properties(${target} PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${incs}"
    INTERFACE_LINK_LIBRARIES "${libs};${ARG_INTERFACE}")
  message(STATUS "Found ${target}: ${libs}")
endfunction()

# Library names that configure took from the environment.
if(NOT DEFINED BUFRLIB_NAME AND DEFINED ENV{BUFRLIB_NAME})
  set(BUFRLIB_NAME "$ENV{BUFRLIB_NAME}")
endif()
if(NOT DEFINED GRIB2CLIB_NAME AND DEFINED ENV{GRIB2CLIB_NAME})
  set(GRIB2CLIB_NAME "$ENV{GRIB2CLIB_NAME}")
endif()
# configure takes these as linker flags, e.g. -lbufr_4
string(REGEX REPLACE "^-l" "" _met_bufr_name "${BUFRLIB_NAME}")
string(REGEX REPLACE "^-l" "" _met_g2c_name "${GRIB2CLIB_NAME}")

###
# Always required
###

met_find_dependency(MET::netcdf NETCDF
  HEADER netcdf
  LIBRARIES netcdf_c++4 netcdf)

met_find_dependency(MET::gsl GSL
  HEADER gsl/gsl_version.h
  LIBRARIES gsl gslcblas)

find_package(ZLIB REQUIRED)

if(MET_ENABLE_OPENMP)
  find_package(OpenMP COMPONENTS CXX)
  if(NOT OpenMP_CXX_FOUND)
    message(WARNING "OpenMP not found; building without it. "
            "Set MET_ENABLE_OPENMP=OFF to silence this warning.")
    set(MET_ENABLE_OPENMP OFF CACHE BOOL "" FORCE)
  endif()
endif()

###
# Required by optional components
###

if(MET_ENABLE_PB2NC OR MET_DEVELOPMENT)
  if(_met_bufr_name)
    set(_names "${_met_bufr_name}")
  else()
    set(_names "bufr|bufr_4")
  endif()
  met_find_dependency(MET::bufr BUFR LIBRARIES "${_names}")
endif()

if(MET_ENABLE_GRIB2)
  if(_met_g2c_name)
    set(_names "${_met_g2c_name}")
  else()
    set(_names "g2c|grib2c")
  endif()
  met_find_dependency(MET::g2c GRIB2C
    HEADER grib2.h
    LIBRARIES "${_names}" jasper png
    INTERFACE ZLIB::ZLIB)
endif()

if(MET_ENABLE_PYTHON)
  # configure is pointed at Python through MET_PYTHON_BIN_EXE
  if(NOT Python3_EXECUTABLE)
    if(MET_PYTHON_BIN_EXE)
      set(Python3_EXECUTABLE "${MET_PYTHON_BIN_EXE}")
    elseif(DEFINED ENV{MET_PYTHON_BIN_EXE})
      set(Python3_EXECUTABLE "$ENV{MET_PYTHON_BIN_EXE}")
    endif()
  endif()
  find_package(Python3 REQUIRED COMPONENTS Interpreter Development.Embed)
endif()

if(MET_ENABLE_UGRID)
  # Atlas and ecKit are normally installed together (e.g. metview-bundle),
  # so each one's location is also searched for the other.
  met_find_dependency(MET::eckit ECKIT
    HEADER eckit/eckit.h
    LIBRARIES eckit eckit_mpi eckit_geometry
    ALSO_SEARCH ATLAS)
  met_find_dependency(MET::atlas ATLAS
    ALSO_SEARCH ECKIT
    HEADER atlas/grid/Grid.h
    LIBRARIES atlas
    INTERFACE MET::eckit)
endif()

if(MET_ENABLE_LIDAR2NC OR MET_ENABLE_MODIS)
  met_find_dependency(MET::hdf4 HDF
    HEADER mfhdf.h
    LIBRARIES mfhdf df jpeg
    INTERFACE ZLIB::ZLIB)
endif()

if(MET_ENABLE_MODIS)
  met_find_dependency(MET::hdfeos HDFEOS
    HEADER HdfEosDef.h
    LIBRARIES hdfeos Gctp
    INTERFACE MET::hdf4)
endif()

if(MET_DEVELOPMENT)
  find_package(BISON 3.0 REQUIRED)
endif()
