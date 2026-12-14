add_executable(pcp_combine
    pcp_combine.cc
)

target_link_libraries(pcp_combine PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_statistics
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

install(TARGETS pcp_combine)
