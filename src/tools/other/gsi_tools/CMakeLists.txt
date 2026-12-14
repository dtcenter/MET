add_executable(gsid2mpr
    gsid2mpr.h
    gsi_record.h
    gsi_record.cc
    conv_record.h
    conv_record.cc
    rad_record.h
    rad_record.cc
    gsi_util.h
    gsi_util.cc
    gsid2mpr.cc
    conv_offsets.h
    rad_offsets.h
    rad_config.h
    rad_config.cc
    ftto.h
)

target_link_libraries(gsid2mpr PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_log
    vx_math
    vx_stat_out
    vx_util
)

add_executable(gsidens2orank
    gsidens2orank.h
    gsi_record.h
    gsi_record.cc
    conv_record.h
    conv_record.cc
    rad_record.h
    rad_record.cc
    gsi_util.h
    gsi_util.cc
    gsidens2orank.cc
    conv_offsets.h
    rad_offsets.h
    rad_config.h
    rad_config.cc
    ftto.h
)

target_link_libraries(gsidens2orank PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d_factory
    vx_gsl_prob
    vx_log
    vx_math
    vx_stat_out
    vx_statistics
    vx_util
)

install(TARGETS gsid2mpr gsidens2orank)
