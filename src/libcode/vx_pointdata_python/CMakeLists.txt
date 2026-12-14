add_library(vx_pointdata_python STATIC
    pointdata_python.h
    pointdata_python.cc
    pointdata_from_array.h
    pointdata_from_array.cc
    pointdata_from_array.hpp
    python_pointdata.h
    python_pointdata.cc
    python_pointdata.hpp
)

target_include_directories(vx_pointdata_python PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_pointdata_python PUBLIC
    vx_color
    vx_config
    vx_data2d
    vx_log
    vx_math
    vx_nc_obs
    vx_python3_utils
    vx_statistics
    vx_util
    Python3::Python
)
