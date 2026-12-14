add_library(vx_data2d_nc_cf STATIC
    nc_cf_file.cc
    nc_cf_file.h
    var_info_nc_cf.cc
    var_info_nc_cf.h
    data2d_nc_cf.cc
    data2d_nc_cf.h
    vx_data2d_nc_cf.h
)

target_include_directories(vx_data2d_nc_cf PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_data2d_nc_cf PUBLIC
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
