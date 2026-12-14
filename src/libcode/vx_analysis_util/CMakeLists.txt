add_library(vx_analysis_util STATIC
    analysis_utils.cc
    analysis_utils.h
    by_case_info.cc
    by_case_info.h
    mode_atts.cc
    mode_atts.h
    mode_job.cc
    mode_job.h
    mode_line.cc
    mode_line.h
    stat_job.cc
    stat_job.h
    stat_line.cc
    stat_line.h
    time_series.cc
    time_series.h
    vx_analysis_util.h
)

target_include_directories(vx_analysis_util PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_analysis_util PUBLIC
    vx_cal
    vx_color
    vx_config
    vx_grid
    vx_log
    vx_math
    vx_shapedata
    vx_stat_out
    vx_statistics
    vx_time_series
    vx_util
)
