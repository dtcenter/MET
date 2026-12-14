add_library(vx_summary STATIC
    summary_calc.cc
    summary_calc.h
    summary_calc_max.cc
    summary_calc_max.h
    summary_calc_mean.cc
    summary_calc_mean.h
    summary_calc_median.cc
    summary_calc_median.h
    summary_calc_min.cc
    summary_calc_min.h
    summary_calc_sum.cc
    summary_calc_sum.h
    summary_calc_percentile.cc
    summary_calc_percentile.h
    summary_calc_range.cc
    summary_calc_range.h
    summary_calc_stdev.cc
    summary_calc_stdev.h
    summary_key.cc
    summary_key.h
    summary_obs.cc
    summary_obs.h
    time_summary_interval.cc
    time_summary_interval.h
    vx_summary.h
)

target_include_directories(vx_summary PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_summary PUBLIC
    vx_cal
    vx_config
    vx_log
    vx_math
    vx_util
)
