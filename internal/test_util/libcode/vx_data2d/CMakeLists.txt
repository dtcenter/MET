add_executable(test_table_read
    test_table_read.cc
)

target_link_libraries(test_table_read PRIVATE
    vx_data2d
    vx_log
    vx_util
)

add_executable(dump_default_table
    dump_default_table.cc
)

target_link_libraries(dump_default_table PRIVATE
    vx_data2d
    vx_util
)
