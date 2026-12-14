add_executable(test_config
    test_config.cc
)

target_link_libraries(test_config PRIVATE
    vx_config
    vx_util
)

add_executable(test_user_func
    test_user_func.cc
)

target_link_libraries(test_user_func PRIVATE
    vx_config
    vx_util
)

add_executable(test_lookup
    test_lookup.cc
)

target_link_libraries(test_lookup PRIVATE
    vx_config
    vx_util
)

add_executable(test_lookup2
    test_lookup2.cc
)

target_link_libraries(test_lookup2 PRIVATE
    vx_config
    vx_util
)

add_executable(test_lookup3
    test_lookup3.cc
)

target_link_libraries(test_lookup3 PRIVATE
    vx_config
    vx_util
)

add_executable(test_string
    test_string.cc
)

target_link_libraries(test_string PRIVATE
    vx_config
    vx_util
)

add_executable(test_thresh
    test_thresh.cc
)

target_link_libraries(test_thresh PRIVATE
    vx_config
    vx_util
)

add_executable(test_string_then_config
    test_string_then_config.cc
)

target_link_libraries(test_string_then_config PRIVATE
    vx_config
    vx_util
)

add_executable(test_met_478
    test_met_478.cc
)

target_link_libraries(test_met_478 PRIVATE
    vx_config
    vx_util
)
