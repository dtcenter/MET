add_executable(gen_ens_prod
    gen_ens_prod.cc
    gen_ens_prod_conf_info.cc
    compute_eas.cc
    compute_eas.h
    gen_ens_prod.h
    gen_ens_prod_conf_info.h
)

target_link_libraries(gen_ens_prod PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_nc_met
    vx_grid
    vx_log
    vx_math
    vx_nc_obs
    vx_nc_util
    vx_regrid
    vx_stat_out
    vx_statistics
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

install(TARGETS gen_ens_prod)
