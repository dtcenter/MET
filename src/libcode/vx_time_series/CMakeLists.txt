add_library(vx_time_series STATIC
    compute_swinging_door.cc
    compute_swinging_door.h
    time_series_util.cc
    time_series_util.h
    vx_time_series.h
)

target_include_directories(vx_time_series PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_time_series PUBLIC
    vx_cal
    vx_config
    vx_log
    vx_math
    vx_util
)
