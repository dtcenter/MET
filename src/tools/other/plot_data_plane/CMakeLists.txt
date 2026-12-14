add_executable(plot_data_plane
    plot_data_plane.cc
)

target_link_libraries(plot_data_plane PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_grib
    vx_data2d_nc_met
    vx_data2d_nc_wrf
    vx_grid
    vx_log
    vx_math
    vx_plot_util
    vx_util
)

if(MET_ENABLE_PYTHON)
  target_link_libraries(plot_data_plane PRIVATE
      vx_data2d_python
      vx_python3_utils
  )
endif()

install(TARGETS plot_data_plane)
