add_library(vx_plot_util STATIC
    map_region.cc
    map_region.h
    vx_plot_util.cc
    vx_plot_util.h
    data_plane_plot.cc
    data_plane_plot.h
)

target_include_directories(vx_plot_util PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_plot_util PUBLIC
    vx_color
    vx_config
    vx_grid
    vx_log
    vx_math
    vx_nav
    vx_ps
    vx_pxm
    vx_render
    vx_util
)
