add_executable(rmw_analysis
    rmw_analysis.cc
    rmw_analysis_conf_info.cc
    rmw_analysis.h
    rmw_analysis_conf_info.h
)

target_link_libraries(rmw_analysis PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_nc_util
    vx_statistics
    vx_tc_util
    vx_util
    MET::netcdf
)

install(TARGETS rmw_analysis)
