add_executable(mode_analysis
    mode_analysis.cc
    config_to_att.cc
    config_to_att.h
)

target_link_libraries(mode_analysis PRIVATE
    vx_analysis_util
    vx_config
    vx_log
    vx_math
    vx_util
)

install(TARGETS mode_analysis)
