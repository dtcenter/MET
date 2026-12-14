add_executable(wavelet_stat
    wavelet_stat.cc
    wavelet_stat_conf_info.cc
    wavelet_stat.h
    wavelet_stat_conf_info.h
)

target_link_libraries(wavelet_stat PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_gsl_prob
    vx_log
    vx_math
    vx_nc_util
    vx_plot_util
    vx_ps
    vx_pxm
    vx_regrid
    vx_render
    vx_stat_out
    vx_statistics
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

install(TARGETS wavelet_stat)
