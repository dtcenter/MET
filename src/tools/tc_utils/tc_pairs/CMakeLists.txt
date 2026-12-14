add_executable(tc_pairs
    tc_pairs.cc
    acerr.f
    clip_shif.f
    tc_pairs_conf_info.cc
    tc_pairs.h
    tc_pairs_conf_info.h
)

target_link_libraries(tc_pairs PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d_nc_met
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_statistics
    vx_tc_util
    vx_util
)

install(TARGETS tc_pairs)
