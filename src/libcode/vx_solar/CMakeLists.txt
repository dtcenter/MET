add_library(vx_solar STATIC
    astro_constants.h
    siderial.cc
    siderial.h
    solar.cc
    solar.h
)

target_include_directories(vx_solar PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_solar PUBLIC
    vx_cal
    vx_math
)
