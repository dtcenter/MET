add_library(vx_physics STATIC
    thermo.cc
    thermo.h
)

target_include_directories(vx_physics PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_physics PUBLIC
    vx_log
    vx_util
)
