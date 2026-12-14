add_executable(test_series_data
    test_series_data.cc
)

target_link_libraries(test_series_data PRIVATE
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_series_data
    vx_util
)
