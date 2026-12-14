add_library(vx_nc_obs STATIC
    met_point_data.cc
    met_point_data.h
    nc_obs_util.cc
    nc_obs_util.h
    nc_point_obs.cc
    nc_point_obs.h
    nc_point_obs_in.cc
    nc_point_obs_in.h
    nc_point_obs_out.cc
    nc_point_obs_out.h
    nc_summary.cc
    nc_summary.h
)

target_include_directories(vx_nc_obs PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_nc_obs PUBLIC
    vx_cal
    vx_config
    vx_log
    vx_math
    vx_nc_util
    vx_summary
    vx_util
    MET::netcdf
)
