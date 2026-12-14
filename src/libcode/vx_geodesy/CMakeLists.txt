add_library(vx_geodesy STATIC
    spheroid.cc
    spheroid.h
    vx_geodesy.h
)

target_include_directories(vx_geodesy PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_geodesy PUBLIC
    vx_log
    vx_math
    vx_util
)
