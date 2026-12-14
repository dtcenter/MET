add_executable(point2grid
    point2grid.cc
    point2grid_conf_info.h
    point2grid_conf_info.cc
)

target_link_libraries(point2grid PRIVATE
    vx_analysis_util
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_nc_cf
    vx_data2d_nc_met
    vx_grid
    vx_log
    vx_math
    vx_nc_obs
    vx_nc_util
    vx_regrid
    vx_statistics
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

if(MET_ENABLE_PYTHON)
  target_link_libraries(point2grid PRIVATE
      vx_pointdata_python
  )
endif()

install(TARGETS point2grid)
