add_library(vx_ps STATIC
    documentmedia_to_string.cc
    documentmedia_to_string.h
    documentorientation_to_string.cc
    documentorientation_to_string.h
    fontfamily_to_string.cc
    fontfamily_to_string.h
    vx_ps.cc
    vx_ps.h
    ps_text.cc
    ps_text.h
    table_helper.cc
    table_helper.h
)

target_include_directories(vx_ps PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_ps PUBLIC
    vx_afm
    vx_color
    vx_log
    vx_math
    vx_render
    vx_util
)

# Regenerated into the source tree by the met_regenerate_sources target
# (MET_DEVELOPMENT=ON only).
met_enum_to_string(vx_ps.h -concat_string)
