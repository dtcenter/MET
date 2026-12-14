add_executable(tc_stat
    tc_stat.cc
    tc_stat_conf_info.cc
    tc_stat_files.cc
    tc_stat_job.cc
    tc_stat.h
    tc_stat_conf_info.h
    tc_stat_files.h
    tc_stat_job.h
)

target_link_libraries(tc_stat PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d_nc_met
    vx_grid
    vx_log
    vx_math
    vx_stat_out
    vx_statistics
    vx_tc_util
    vx_util
)

install(TARGETS tc_stat)
