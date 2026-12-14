add_library(vx_statistics STATIC
    apply_mask.cc
    apply_mask.h
    grid_closed_poly.cc
    grid_closed_poly.h
    compute_ci.cc
    compute_ci.h
    contable.cc
    contable.h
    contable_stats.cc
    contable_nx2.cc
    compute_stats.cc
    compute_stats.h
    met_stats.cc
    met_stats.h
    ens_stats.cc
    ens_stats.h
    pair_base.cc
    pair_base.h
    pair_data_point.cc
    pair_data_point.h
    pair_data_ensemble.cc
    pair_data_ensemble.h
    read_climo.cc
    read_climo.h
    obs_err.cc
    obs_err.h
    vx_statistics.h
)

target_include_directories(vx_statistics PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_statistics PUBLIC
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_grib
    vx_gis
    vx_grid
    vx_gsl_prob
    vx_log
    vx_math
    vx_regrid
    vx_seeps
    vx_shapedata
    vx_util
    MET::gsl
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)
