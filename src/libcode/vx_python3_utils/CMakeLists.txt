add_library(vx_python3_utils STATIC
    wchar_argv.h
    wchar_argv.cc
    python3_dict.h
    python3_dict.cc
    python3_list.h
    python3_list.cc
    python3_script.h
    python3_script.cc
    python3_numpy.h
    python3_numpy.cc
    python3_util.h
    python3_util.cc
    vx_python3_utils.h
    global_python.h
)

target_include_directories(vx_python3_utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_python3_utils PUBLIC
    vx_log
    vx_math
    vx_util
    Python3::Python
)
