add_library(vx_gnomon STATIC
    gnomon.cc
    gnomon.h
)

target_include_directories(vx_gnomon PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_gnomon PUBLIC
    vx_log
    vx_math
)
