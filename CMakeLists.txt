# CMake build for MET.
#
# Quick start, from the top of the source tree:
#
#   cmake -S . -B build -DMET_ENABLE_ALL=ON -DCMAKE_INSTALL_PREFIX=<prefix>
#   cmake --build build -j 8
#   cmake --install build
#
# Dependencies are located from the same MET_<NAME>, MET_<NAME>INC and
# MET_<NAME>LIB variables that ./configure reads (see
# cmake/MetDependencies.cmake), so an environment prepared for configure
# works unchanged. The options below mirror configure's --enable flags.
#
# Each library and tool is defined by the CMakeLists.txt in its own
# directory. Libraries list only their direct dependencies; CMake orders
# the static libraries on each link line.

cmake_minimum_required(VERSION 3.20)

project(MET
  DESCRIPTION "Model Evaluation Tools"
  HOMEPAGE_URL "https://github.com/dtcenter/MET"
  LANGUAGES C CXX)

if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
  message(FATAL_ERROR "Build MET out of source, e.g. cmake -S . -B build. "
          "An in-source CMake build would collide with the autotools files.")
endif()

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(GNUInstallDirs)

###
# Options
###

# Like configure, take the default from the MET_CXX_STANDARD environment variable
if(NOT "$ENV{MET_CXX_STANDARD}" STREQUAL "")
  set(_met_cxx_standard "$ENV{MET_CXX_STANDARD}")
else()
  set(_met_cxx_standard 17)
endif()
set(MET_CXX_STANDARD ${_met_cxx_standard} CACHE STRING "C++ standard to compile with (11, 14 or 17)")
set(MET_BUILD_VERSION "$ENV{MET_BUILD_VERSION}" CACHE STRING "Version string (default: development)")
if(NOT MET_BUILD_VERSION)
  set(MET_BUILD_VERSION development)
endif()

# Optional components, off by default as in configure.
option(MET_ENABLE_ALL      "Enable GRIB2, Python, UGRID, lidar2nc and MODIS (not the profiler)" OFF)
option(MET_ENABLE_GRIB2    "Read GRIB2 files (needs g2c, jasper, png)" OFF)
option(MET_ENABLE_PYTHON   "Python embedding (needs Python 3 development files)" OFF)
option(MET_ENABLE_UGRID    "Unstructured grid support (needs Atlas and ecKit)" OFF)
option(MET_ENABLE_LIDAR2NC "Build lidar2nc (needs HDF4)" OFF)
option(MET_ENABLE_MODIS    "Build modis_regrid (needs HDF4 and HDF-EOS2)" OFF)
option(MET_ENABLE_PROFILER "Compile with -DWITH_PROFILER" OFF)
if(MET_ENABLE_ALL)
  foreach(opt GRIB2 PYTHON UGRID LIDAR2NC MODIS)
    set(MET_ENABLE_${opt} ON)
  endforeach()
endif()

option(MET_ENABLE_OPENMP "Use OpenMP when the compiler supports it" ON)
option(MET_ENABLE_BLOCK4 "Compile with -DBLOCK4; disable if PrepBUFR files cause trouble" ON)
option(MET_ENABLE_STATIC_LINKING "Link the tools with -static" OFF)

# Tools, on by default as in configure.
set(MET_TOOL_OPTIONS
    ASCII2NC ENSEMBLE_STAT GEN_ENS_PROD GEN_VX_MASK GIS_UTILS GRID_STAT
    GSI_TOOLS IODA2NC MADIS2NC MODE MODE_ANALYSIS MODE_TIME_DOMAIN PAIR_STAT
    PB2NC PCP_COMBINE PLOT_DATA_PLANE PLOT_POINT_OBS POINT2GRID POINT_STAT
    REGRID_DATA_PLANE SERIES_ANALYSIS SHIFT_DATA_PLANE STAT_ANALYSIS
    TC_UTILS WAVELET_STAT WWMCA)
foreach(tool IN LISTS MET_TOOL_OPTIONS)
  string(TOLOWER "${tool}" tool_lc)
  option(MET_ENABLE_${tool} "Build ${tool_lc}" ON)
endforeach()

# Development mode: as configure does when MET_DEVELOPMENT is set in the
# environment, also build enum_to_string, src/tools/dev_utils and
# internal/test_util, and add the met_regenerate_sources target.
if(DEFINED ENV{MET_DEVELOPMENT} AND NOT "$ENV{MET_DEVELOPMENT}" STREQUAL "")
  set(_met_dev_default ON)
else()
  set(_met_dev_default OFF)
endif()
option(MET_DEVELOPMENT "Build development tools and unit test utilities" ${_met_dev_default})

# Fortran is needed only for pb2nc and tc_pairs.
if(MET_ENABLE_PB2NC OR MET_ENABLE_TC_UTILS)
  enable_language(Fortran)
endif()

###
# Compiler settings
###

set(CMAKE_CXX_STANDARD ${MET_CXX_STANDARD})
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)    # -std=c++17 rather than -std=gnu++17

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")

# Installed tools keep the directories of the external libraries they link
# in their RPATH, as configure builds do when LDFLAGS carries -Wl,-rpath.
if(NOT DEFINED CMAKE_INSTALL_RPATH_USE_LINK_PATH)
  set(CMAKE_INSTALL_RPATH_USE_LINK_PATH ON)
endif()

# Data files are read from here at run time unless the MET_BASE environment
# variable overrides it.
set(MET_BASE "${CMAKE_INSTALL_FULL_DATADIR}/met" CACHE PATH
    "Location of the installed MET data files, compiled into the tools")

if(MET_ENABLE_GRIB2)
  add_compile_definitions(WITH_GRIB2)
endif()
if(MET_ENABLE_UGRID)
  add_compile_definitions(WITH_UGRID)
endif()
if(MET_ENABLE_PROFILER)
  add_compile_definitions(WITH_PROFILER)
endif()
if(MET_ENABLE_BLOCK4)
  add_compile_definitions(BLOCK4)
endif()
if(MET_ENABLE_STATIC_LINKING)
  add_link_options(-static)
endif()

include(MetDependencies)
include(MetHelpers)

if(MET_ENABLE_PYTHON)
  add_compile_definitions(WITH_PYTHON MET_PYTHON_BIN_EXE="${Python3_EXECUTABLE}")
endif()

# The config.h that ./configure would write; see cmake/met_config.h.in.
include(CheckSymbolExists)
check_symbol_exists(isatty "unistd.h" HAVE_ISATTY)
set(ENABLE_PYTHON ${MET_ENABLE_PYTHON})
# Also define ENABLE_<X> for each enabled tool and feature, as configure
# does. No source tests them, but scripts/Makefile reads them to choose the
# tests that "make test" runs.
set(MET_ENABLE_DEFINES "")
foreach(x IN LISTS MET_TOOL_OPTIONS ITEMS GRIB2 LIDAR2NC MODIS UGRID PROFILER)
  if(MET_ENABLE_${x})
    string(APPEND MET_ENABLE_DEFINES "#define ENABLE_${x} /**/\n")
  endif()
endforeach()
configure_file(cmake/met_config.h.in "${PROJECT_BINARY_DIR}/include/config.h")

###
# Components
###

add_subdirectory(src)
add_subdirectory(data)
add_subdirectory(scripts)
if(MET_DEVELOPMENT)
  add_subdirectory(internal/test_util)
endif()

###
# Summary
###

message(STATUS "MET ${MET_BUILD_VERSION}: install prefix ${CMAKE_INSTALL_PREFIX}, MET_BASE ${MET_BASE}")
foreach(opt GRIB2 PYTHON UGRID LIDAR2NC MODIS OPENMP PROFILER)
  message(STATUS "  MET_ENABLE_${opt}: ${MET_ENABLE_${opt}}")
endforeach()
message(STATUS "  MET_DEVELOPMENT: ${MET_DEVELOPMENT}")
