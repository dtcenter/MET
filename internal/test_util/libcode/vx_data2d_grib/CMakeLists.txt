add_executable(test_read_grib1
    test_read_grib1.cc
)

target_link_libraries(test_read_grib1 PRIVATE
    vx_data2d
    vx_data2d_grib
    vx_log
    vx_util
)
