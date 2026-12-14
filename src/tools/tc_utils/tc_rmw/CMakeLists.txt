add_executable(tc_rmw
    tc_rmw.cc
    tc_rmw_conf_info.cc
    tc_rmw_wind_converter.cc
    tc_rmw.h
    tc_rmw_conf_info.h
    tc_rmw_wind_converter.h
)

target_link_libraries(tc_rmw PRIVATE
    vx_cal
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_nc_met
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_regrid
    vx_series_data
    vx_tc_util
    vx_util
    MET::netcdf
)

install(TARGETS tc_rmw)
