add_executable(madis2nc
    madis2nc.cc
    madis2nc_conf_info.cc
    madis2nc.h
    madis2nc_conf_info.h
)

target_link_libraries(madis2nc PRIVATE
    vx_cal
    vx_color
    vx_config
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

install(TARGETS madis2nc)
