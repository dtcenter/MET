add_executable(test_thermo
    test_thermo.cc
)

target_link_libraries(test_thermo PRIVATE
    vx_log
    vx_physics
    vx_util
)
