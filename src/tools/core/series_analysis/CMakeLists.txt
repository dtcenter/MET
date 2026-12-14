add_executable(series_analysis
    series_analysis.cc
    series_analysis_conf_info.cc
    series_analysis.h
    series_analysis_conf_info.h
)

target_link_libraries(series_analysis PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_nc_met
    vx_grid
    vx_gsl_prob
    vx_log
    vx_math
    vx_nc_util
    vx_regrid
    vx_stat_out
    vx_statistics
    vx_util
    MET::netcdf
)

install(TARGETS series_analysis)
