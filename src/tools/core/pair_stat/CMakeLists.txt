add_executable(pair_stat
    pair_stat.cc
    pair_stat_conf_info.cc
    pair_stat.h
    pair_stat_conf_info.h
)

target_link_libraries(pair_stat PRIVATE
    vx_analysis_util
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_gsl_prob
    vx_ioda
    vx_log
    vx_math
    vx_nc_obs
    vx_nc_util
    vx_regrid
    vx_seeps
    vx_stat_out
    vx_statistics
    vx_util
    MET::netcdf
)

install(TARGETS pair_stat)
