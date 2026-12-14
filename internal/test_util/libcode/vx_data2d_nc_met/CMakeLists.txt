add_executable(test_read_nc_met
    test_read_nc_met.cc
)

target_link_libraries(test_read_nc_met PRIVATE
    vx_data2d
    vx_data2d_nc_met
    vx_log
    vx_util
)
