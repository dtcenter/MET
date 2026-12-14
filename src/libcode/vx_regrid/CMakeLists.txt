add_library(vx_regrid STATIC
    vx_regrid.h
    vx_regrid.cc
    vx_regrid_budget.cc
)

target_include_directories(vx_regrid PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_regrid PUBLIC
    vx_config
    vx_grid
    vx_log
    vx_math
    vx_util
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)
