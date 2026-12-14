add_executable(point_stat
    point_stat.cc
    point_stat_conf_info.cc
    point_stat.h
    point_stat_conf_info.h
)

target_link_libraries(point_stat PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_grib
    vx_grid
    vx_gsl_prob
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

if(MET_ENABLE_PYTHON)
  target_link_libraries(point_stat PRIVATE
      vx_data2d_nc_met
      vx_pointdata_python
  )
endif()

if(MET_ENABLE_UGRID)
  target_link_libraries(point_stat PRIVATE
      vx_data2d_ugrid
  )
endif()

install(TARGETS point_stat)
