add_library(vx_data2d_ugrid STATIC
    ugrid_file.cc
    ugrid_file.h
    var_info_ugrid.cc
    var_info_ugrid.h
    data2d_ugrid.cc
    data2d_ugrid.h
    vx_data2d_ugrid.h
)

target_include_directories(vx_data2d_ugrid PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_data2d_ugrid PUBLIC
    vx_cal
    vx_config
    vx_data2d
    vx_data2d_grib
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_util
    MET::netcdf
)
