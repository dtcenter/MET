add_executable(test_read
    test_read.cc
)

target_link_libraries(test_read PRIVATE
    vx_log
    vx_tc_util
    vx_util
)

add_executable(test_read_prob
    test_read_prob.cc
)

target_link_libraries(test_read_prob PRIVATE
    vx_log
    vx_tc_util
    vx_util
)

add_executable(test_read_rmw
    test_read_rmw.cc
)

target_link_libraries(test_read_rmw PRIVATE
    vx_log
    vx_nc_util
    vx_tc_util
    vx_util
    MET::netcdf
)
