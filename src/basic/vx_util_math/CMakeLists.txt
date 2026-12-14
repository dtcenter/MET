add_library(vx_util_math STATIC
    so3.cc
    so3.h
)

target_include_directories(vx_util_math PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_util_math PUBLIC
    vx_log
    vx_math
    vx_util
)
