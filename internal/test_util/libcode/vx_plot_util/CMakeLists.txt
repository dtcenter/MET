add_executable(test_map_region
    test_map_region.cc
)

target_link_libraries(test_map_region PRIVATE
    vx_log
    vx_plot_util
    vx_util
)
