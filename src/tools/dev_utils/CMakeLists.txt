add_executable(chk4copyright
    chk4copyright.cc
)

target_link_libraries(chk4copyright PRIVATE
    vx_log
    vx_util
)

add_executable(reformat_map_data
    reformat_map_data.cc
)

target_link_libraries(reformat_map_data PRIVATE
    vx_log
    vx_util
)

add_executable(reformat_county_data
    reformat_county_data.cc
)

target_link_libraries(reformat_county_data PRIVATE
    vx_log
    vx_util
)

add_executable(pbtime
    pbtime.cc
    ../other/pb2nc/openpb.f
    ../other/pb2nc/readpb.f
)

target_link_libraries(pbtime PRIVATE
    vx_cal
    vx_config
    vx_log
    vx_pb_util
    MET::bufr
)

add_executable(gribtab_dat_to_flat
    gribtab.dat_to_flat.cc
    ../other/pb2nc/openpb.f
    ../other/pb2nc/readpb.f
)

target_link_libraries(gribtab_dat_to_flat PRIVATE
    vx_log
    vx_util
    MET::bufr
)

add_executable(nceptab_to_flat
    nceptab_to_flat.cc
    ../other/pb2nc/openpb.f
    ../other/pb2nc/readpb.f
)

target_link_libraries(nceptab_to_flat PRIVATE
    vx_log
    vx_util
    MET::bufr
)

add_executable(insitu_nc_to_ascii
    insitu_nc_to_ascii.cc
    insitu_nc_file.cc
    insitu_nc_file.h
)

target_link_libraries(insitu_nc_to_ascii PRIVATE
    vx_cal
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_util
    MET::netcdf
)

add_executable(swinging_door
    swinging_door.cc
    met_nc_file.cc
    met_nc_file.h
)

target_link_libraries(swinging_door PRIVATE
    vx_cal
    vx_log
    vx_math
    vx_nc_util
    vx_time_series
    vx_util
    MET::netcdf
)

add_executable(gen_climo_bin
    gen_climo_bin.cc
)

target_link_libraries(gen_climo_bin PRIVATE
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_nc_util
    vx_util
    MET::netcdf
)

install(TARGETS chk4copyright reformat_map_data reformat_county_data pbtime gribtab_dat_to_flat nceptab_to_flat insitu_nc_to_ascii swinging_door gen_climo_bin)

add_subdirectory(shapefiles)
