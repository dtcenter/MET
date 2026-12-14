add_library(vx_data2d_factory STATIC
    is_netcdf_file.cc
    is_netcdf_file.h
    is_grib_file.cc
    is_grib_file.h
    is_bufr_file.cc
    is_bufr_file.h
    parse_file_list.cc
    parse_file_list.h
    var_info_factory.cc
    var_info_factory.h
    data2d_factory_utils.cc
    data2d_factory_utils.h
    data2d_factory.cc
    data2d_factory.h
    vx_data2d_factory.h
)

target_include_directories(vx_data2d_factory PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_data2d_factory PUBLIC
    vx_cal
    vx_config
    vx_data2d
    vx_data2d_grib
    vx_data2d_nc_cf
    vx_data2d_nc_met
    vx_data2d_nc_wrf
    vx_grid
    vx_log
    vx_nc_util
    vx_util
    MET::netcdf
)

if(MET_ENABLE_GRIB2)
  target_link_libraries(vx_data2d_factory PUBLIC
      vx_data2d_grib2
  )
endif()

if(MET_ENABLE_PYTHON)
  target_link_libraries(vx_data2d_factory PUBLIC
      vx_data2d_python
  )
endif()

if(MET_ENABLE_UGRID)
  target_link_libraries(vx_data2d_factory PUBLIC
      vx_data2d_ugrid
  )
else()
  # vx_data2d_ugrid is not built, but this target includes
  # its headers outside of an #ifdef, so it still needs them.
  target_include_directories(vx_data2d_factory PRIVATE ${PROJECT_SOURCE_DIR}/src/libcode/vx_data2d_ugrid)
endif()
