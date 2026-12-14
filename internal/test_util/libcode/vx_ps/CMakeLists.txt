add_executable(test_ps
    test_ps.cc
)

target_link_libraries(test_ps PRIVATE
    vx_log
    vx_ps
    vx_util
)
