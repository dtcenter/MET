add_executable(lidar2nc
    lidar2nc.cc
    hdf_utils.h
    hdf_utils.cc
    calipso_5km.cc
    calipso_5km.h
)

target_link_libraries(lidar2nc PRIVATE
    vx_cal
    vx_data2d_factory
    vx_grid
    vx_log
    vx_math
    vx_nc_obs
    vx_nc_util
    vx_util
    MET::hdf4
    MET::netcdf
)

install(TARGETS lidar2nc)
