add_executable(plot_point_obs
    plot_point_obs.cc
    plot_point_obs_conf_info.cc
    plot_point_obs.h
    plot_point_obs_conf_info.h
)

target_link_libraries(plot_point_obs PRIVATE
    vx_analysis_util
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_gsl_prob
    vx_log
    vx_math
    vx_nc_obs
    vx_nc_util
    vx_plot_util
    vx_ps
    vx_pxm
    vx_regrid
    vx_render
    vx_stat_out
    vx_statistics
    vx_util
)

if(MET_ENABLE_PYTHON)
  target_link_libraries(plot_point_obs PRIVATE
      vx_pointdata_python
  )
endif()

install(TARGETS plot_point_obs)
