add_library(vx_stat_out STATIC
    stat_columns.cc
    stat_columns.h
    stat_hdr_columns.cc
    stat_hdr_columns.h
    stat_hdr_info.cc
    stat_hdr_info.h
    vx_stat_out.h
)

target_include_directories(vx_stat_out PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_stat_out PUBLIC
    vx_analysis_util
    vx_cal
    vx_color
    vx_config
    vx_log
    vx_math
    vx_statistics
    vx_util
)
