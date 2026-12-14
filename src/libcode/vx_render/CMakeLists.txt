add_library(vx_render STATIC
    ascii85_filter.cc
    ascii85_filter.h
    bit_filter.cc
    bit_filter.h
    hex_filter.cc
    hex_filter.h
    ps_filter.cc
    ps_filter.h
    psout_filter.cc
    psout_filter.h
    render_pbm.cc
    render_pcm.cc
    render_pgm.cc
    render_ppm.cc
    renderinfo.cc
    renderinfo.h
    rle_filter.cc
    rle_filter.h
    flate_filter.cc
    flate_filter.h
    uc_queue.cc
    uc_queue.h
    vx_render.h
)

target_include_directories(vx_render PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_render PUBLIC
    vx_color
    vx_log
    vx_ps
    vx_pxm
    vx_util
    ZLIB::ZLIB
)
