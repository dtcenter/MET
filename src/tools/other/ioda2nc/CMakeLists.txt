add_executable(ioda2nc
    ioda2nc.cc
    ioda2nc_conf_info.cc
    ioda2nc_conf_info.h
)

target_link_libraries(ioda2nc PRIVATE
    vx_analysis_util
    vx_cal
    vx_color
    vx_config
    vx_data2d_factory
    vx_data2d_grib
    vx_grid
    vx_ioda
    vx_log
    vx_math
    vx_nc_obs
    vx_nc_util
    vx_statistics
    vx_summary
    vx_util
    MET::netcdf
)

install(TARGETS ioda2nc)
