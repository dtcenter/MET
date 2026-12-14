add_executable(test_ra_dec
    test_ra_dec.cc
)

target_link_libraries(test_ra_dec PRIVATE
    vx_cal
    vx_log
    vx_solar
)
