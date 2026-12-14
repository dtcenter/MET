add_executable(test_read_nccf
    test_read_nccf.cc
)

target_link_libraries(test_read_nccf PRIVATE
    vx_data2d
    vx_data2d_nc_cf
    vx_log
    vx_util
)
