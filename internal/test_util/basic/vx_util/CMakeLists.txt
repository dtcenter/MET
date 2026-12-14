add_executable(test_command_line
    test_command_line.cc
)

target_link_libraries(test_command_line PRIVATE
    vx_log
    vx_util
)

add_executable(test_data_plane
    test_data_plane.cc
)

target_link_libraries(test_data_plane PRIVATE
    vx_log
    vx_util
)

add_executable(test_add_rows
    test_add_rows.cc
)

target_link_libraries(test_add_rows PRIVATE
    vx_log
    vx_util
)

add_executable(test_table_float
    test_table_float.cc
)

target_link_libraries(test_table_float PRIVATE
    vx_log
    vx_util
)

add_executable(test_ascii_header
    test_ascii_header.cc
)

target_link_libraries(test_ascii_header PRIVATE
    vx_log
    vx_util
)
