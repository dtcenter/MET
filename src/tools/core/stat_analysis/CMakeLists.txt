add_executable(stat_analysis
    stat_analysis.cc
    aggr_stat_line.cc
    parse_stat_line.cc
    stat_analysis_job.cc
    skill_score_index_job.cc
    aggr_stat_line.h
    parse_stat_line.h
    skill_score_index_job.h
    stat_analysis.h
    stat_analysis_job.h
)

target_link_libraries(stat_analysis PRIVATE
    vx_analysis_util
    vx_cal
    vx_color
    vx_config
    vx_data2d_grib
    vx_data2d_nc_wrf
    vx_gsl_prob
    vx_log
    vx_math
    vx_seeps
    vx_stat_out
    vx_statistics
    vx_time_series
    vx_util
)

install(TARGETS stat_analysis)
