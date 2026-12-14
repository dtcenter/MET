add_executable(test_pressure_levels
    test_pressure_levels.cc
)

target_link_libraries(test_pressure_levels PRIVATE
    vx_log
    vx_tc_util
    vx_util
)
