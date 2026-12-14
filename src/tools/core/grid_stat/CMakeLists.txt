add_executable(grid_stat
    grid_stat.cc
    grid_stat_conf_info.cc
    grid_stat.h
    grid_stat_conf_info.h
)

target_link_libraries(grid_stat PRIVATE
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
    vx_regrid
    vx_seeps
    vx_stat_out
    vx_statistics
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

if(MET_ENABLE_UGRID)
  target_link_libraries(grid_stat PRIVATE
      vx_data2d_ugrid
  )
endif()

install(TARGETS grid_stat)
