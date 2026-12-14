add_executable(gen_vx_mask
    gen_vx_mask.cc
    gen_vx_mask.h
)

target_link_libraries(gen_vx_mask PRIVATE
    vx_cal
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_grib
    vx_data2d_nc_met
    vx_gis
    vx_grid
    vx_log
    vx_math
    vx_nav
    vx_nc_util
    vx_solar
    vx_statistics
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

install(TARGETS gen_vx_mask)
