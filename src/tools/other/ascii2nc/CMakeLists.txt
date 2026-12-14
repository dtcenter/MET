add_executable(ascii2nc
    ascii2nc.cc
    ascii2nc_conf_info.cc
    ascii2nc_conf_info.h
    file_handler.cc
    file_handler.h
    little_r_handler.cc
    little_r_handler.h
    met_handler.cc
    met_handler.h
    surfrad_handler.cc
    surfrad_handler.h
    wwsis_handler.cc
    wwsis_handler.h
    airnow_handler.cc
    airnow_handler.h
    ndbc_handler.cc
    ndbc_handler.h
    ndbc_locations.cc
    ndbc_locations.h
    airnow_locations.cc
    airnow_locations.h
    aeronet_handler.cc
    aeronet_handler.h
    ismn_handler.cc
    ismn_handler.h
    iabp_handler.cc
    iabp_handler.h
    uscrn_handler.cc
    uscrn_handler.h
)

if(MET_ENABLE_PYTHON)
  target_sources(ascii2nc PRIVATE
      python_handler.h
      python_handler.cc
  )
endif()

target_link_libraries(ascii2nc PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_math
    vx_nc_obs
    vx_nc_util
    vx_statistics
    vx_summary
    vx_util
    MET::netcdf
)

if(MET_ENABLE_PYTHON)
  target_link_libraries(ascii2nc PRIVATE
      vx_python3_utils
      Python3::Python
  )
endif()

install(TARGETS ascii2nc)
