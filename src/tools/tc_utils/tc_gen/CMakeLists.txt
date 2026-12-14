add_executable(tc_gen
    tc_gen.cc
    tc_gen_conf_info.cc
    tc_gen.h
    tc_gen_conf_info.h
)

target_link_libraries(tc_gen PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d_factory
    vx_data2d_nc_met
    vx_gis
    vx_grid
    vx_log
    vx_math
    vx_nav
    vx_nc_util
    vx_regrid
    vx_stat_out
    vx_statistics
    vx_tc_util
    vx_util
    MET::netcdf
)

install(TARGETS tc_gen)
