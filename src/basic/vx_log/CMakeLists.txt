add_library(vx_log STATIC
    concat_string.cc
    concat_string.h
    file_fxns.cc
    file_fxns.h
    indent.cc
    indent.h
    logger.cc
    logger.h
    string_array.cc
    string_array.h
    str_wrappers.cc
    str_wrappers.h
    enum_as_int.hpp
    vx_log.h
)

target_include_directories(vx_log PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# file_fxns.cc falls back on MET_BASE when the environment does not set it
set_property(SOURCE file_fxns.cc APPEND PROPERTY COMPILE_DEFINITIONS MET_BASE="${MET_BASE}")
