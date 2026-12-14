add_library(vx_nav STATIC
    nav.cc
    nav.h
)

target_include_directories(vx_nav PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_nav PUBLIC
    vx_math
)
