add_library(vx_pxm STATIC
    pbm.cc
    pbm.h
    pcm.cc
    pcm.h
    pgm.cc
    pgm.h
    ppm.cc
    ppm.h
    pxm_base.cc
    pxm_base.h
    pxm_utils.cc
    pxm_utils.h
    vx_pxm.h
)

target_include_directories(vx_pxm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_pxm PUBLIC
    vx_color
    vx_log
    vx_math
    vx_util
)
