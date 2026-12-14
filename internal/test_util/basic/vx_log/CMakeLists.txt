add_executable(test_logger
    test_logger.cc
)

target_link_libraries(test_logger PRIVATE
    vx_log
)

add_executable(test_reg_exp
    test_reg_exp.cc
)

target_link_libraries(test_reg_exp PRIVATE
    vx_cal
    vx_log
    vx_util
)
