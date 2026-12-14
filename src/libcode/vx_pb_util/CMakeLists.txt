add_library(vx_pb_util STATIC
    pblock.cc
    pblock.h
    do_blocking.cc
    do_blocking.h
    do_unblocking.cc
    do_unblocking.h
    copy_bytes.cc
    copy_bytes.h
    vx_pb_util.h
)

target_include_directories(vx_pb_util PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_pb_util PUBLIC
    vx_log
)
