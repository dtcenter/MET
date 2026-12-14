add_library(vx_data2d_nc_wrf STATIC
    get_wrf_grid.cc
    get_wrf_grid.h
    wrf_file.cc
    wrf_file.h
    var_info_nc_wrf.cc
    var_info_nc_wrf.h
    data2d_nc_wrf.cc
    data2d_nc_wrf.h
    vx_data2d_nc_wrf.h
)

target_include_directories(vx_data2d_nc_wrf PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_data2d_nc_wrf PUBLIC
    vx_cal
    vx_config
    vx_data2d
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_util
    MET::netcdf
)
