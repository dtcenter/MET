add_library(vx_tc_util STATIC
    atcf_line_base.cc
    atcf_line_base.h
    atcf_offsets.h
    atcf_track_line.cc
    atcf_track_line.h
    atcf_prob_line.cc
    atcf_prob_line.h
    diag_file.cc
    diag_file.h
    track_point.cc
    track_point.h
    track_info.cc
    track_info.h
    track_pair_info.cc
    track_pair_info.h
    prob_info_base.h
    prob_info_base.cc
    prob_info_array.h
    prob_info_array.cc
    prob_rirw_info.h
    prob_rirw_info.cc
    prob_gen_info.h
    prob_gen_info.cc
    prob_rirw_pair_info.h
    prob_rirw_pair_info.cc
    genesis_info.cc
    genesis_info.h
    gen_shape_info.cc
    gen_shape_info.h
    pair_data_genesis.cc
    pair_data_genesis.h
    tc_hdr_columns.cc
    tc_hdr_columns.h
    tc_columns.cc
    tc_columns.h
    tc_stat_line.cc
    tc_stat_line.h
    vx_tc_nc_util.h
    vx_tc_nc_util.cc
    vx_tc_util.h
)

target_include_directories(vx_tc_util PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_tc_util PUBLIC
    vx_cal
    vx_config
    vx_data2d
    vx_gis
    vx_grid
    vx_log
    vx_math
    vx_nav
    vx_nc_util
    vx_util
    MET::netcdf
)
