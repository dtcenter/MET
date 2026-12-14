add_executable(regrid_data_plane
    regrid_data_plane.cc
)

target_link_libraries(regrid_data_plane PRIVATE
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_regrid
    vx_statistics
    vx_util
    MET::netcdf
)

install(TARGETS regrid_data_plane)
