add_library(vx_data2d_python STATIC
    dataplane_from_numpy_array.h
    dataplane_from_numpy_array.cc
    dataplane_from_numpy_array.hpp
    dataplane_from_xarray.h
    dataplane_from_xarray.cc
    grid_from_python_dict.h
    grid_from_python_dict.cc
    python_dataplane.h
    python_dataplane.cc
    data2d_python.h
    data2d_python.cc
    var_info_python.h
    var_info_python.cc
)

target_include_directories(vx_data2d_python PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_data2d_python PUBLIC
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_grid
    vx_log
    vx_math
    vx_pointdata_python
    vx_python3_utils
    vx_statistics
    vx_util
    Python3::Python
)
