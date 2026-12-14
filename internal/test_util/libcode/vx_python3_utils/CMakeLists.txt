add_executable(test_get
    test_get.cc
)

target_link_libraries(test_get PRIVATE
    vx_log
    vx_python3_utils
    vx_util
    Python3::Python
)

add_executable(test_numpy
    test_numpy.cc
)

target_link_libraries(test_numpy PRIVATE
    vx_log
    vx_python3_utils
    vx_util
)
