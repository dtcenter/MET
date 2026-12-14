add_library(vx_series_data STATIC
    series_pdf.cc
    series_pdf.h
    series_data.cc
    series_data.h
)

target_include_directories(vx_series_data PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_series_data PUBLIC
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)
