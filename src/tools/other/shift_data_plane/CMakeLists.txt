add_executable(shift_data_plane
    shift_data_plane.cc
)

target_link_libraries(shift_data_plane PRIVATE
    vx_cal
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

if(MET_ENABLE_PYTHON)
  target_link_libraries(shift_data_plane PRIVATE
      vx_data2d_python
      vx_python3_utils
  )
endif()

install(TARGETS shift_data_plane)
