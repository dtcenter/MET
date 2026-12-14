add_executable(ensemble_stat
    ensemble_stat.cc
    ensemble_stat_conf_info.cc
    ensemble_stat.h
    ensemble_stat_conf_info.h
)

target_link_libraries(ensemble_stat PRIVATE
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
    vx_nc_obs
    vx_nc_util
    vx_regrid
    vx_stat_out
    vx_statistics
    vx_util
    MET::netcdf
)

if(MET_ENABLE_PYTHON)
  target_link_libraries(ensemble_stat PRIVATE
      vx_pointdata_python
  )
endif()

install(TARGETS ensemble_stat)
