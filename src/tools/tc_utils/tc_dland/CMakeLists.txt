add_executable(tc_dland
    tc_dland.cc
    tc_poly.cc
    tc_poly.h
)

target_link_libraries(tc_dland PRIVATE
    vx_cal
    vx_data2d_factory
    vx_data2d_grib
    vx_gnomon
    vx_grid
    vx_log
    vx_math
    vx_nav
    vx_nc_util
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

install(TARGETS tc_dland)
