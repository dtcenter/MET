add_library(vx_data2d_nc_met STATIC
    get_met_grid.cc
    get_met_grid.h
    met_file.cc
    met_file.h
    met_file.hpp
    var_info_nc_met.cc
    var_info_nc_met.h
    data2d_nc_met.cc
    data2d_nc_met.h
    vx_data2d_nc_met.h
)

target_include_directories(vx_data2d_nc_met PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_data2d_nc_met PUBLIC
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
