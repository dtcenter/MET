add_executable(test_is_grib
    test_is_grib.cc
)

target_link_libraries(test_is_grib PRIVATE
    vx_data2d_factory
    vx_log
    vx_util
)

add_executable(test_factory
    test_factory.cc
)

target_link_libraries(test_factory PRIVATE
    vx_data2d
    vx_data2d_factory
    vx_log
    vx_util
)
