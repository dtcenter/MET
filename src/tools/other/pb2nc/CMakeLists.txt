add_executable(pb2nc
    pb2nc.cc
    pb2nc_conf_info.cc
    calcape.f
    calpbl.f
    numpbmsg.f
    openpb.f
    closepb.f
    readpb.f
    dumppb.f
    pb2nc_conf_info.h
)

target_link_libraries(pb2nc PRIVATE
    vx_analysis_util
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_grib
    vx_grid
    vx_log
    vx_math
    vx_nc_obs
    vx_nc_util
    vx_pb_util
    vx_statistics
    vx_summary
    vx_util
    MET::bufr
    MET::netcdf
)

install(TARGETS pb2nc)
