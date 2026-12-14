add_executable(test_spheroid
    test_spheroid.cc
)

target_link_libraries(test_spheroid PRIVATE
    vx_geodesy
    vx_math
)
