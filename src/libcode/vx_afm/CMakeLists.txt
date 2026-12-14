add_library(vx_afm STATIC
    afm.cc
    afm.h
    afm_keywords.cc
    afm_keywords.h
    afm_line.cc
    afm_line.h
    afm_token.cc
    afm_token.h
    afmkeyword_to_string.cc
    afmkeyword_to_string.h
    afmtokentype_to_string.cc
    afmtokentype_to_string.h
    afm_token_types.h
)

target_include_directories(vx_afm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_afm PUBLIC
    vx_log
    vx_util
)

# Regenerated into the source tree by the met_regenerate_sources target
# (MET_DEVELOPMENT=ON only).
met_enum_to_string(afm_keywords.h -concat_string)
met_enum_to_string(afm_token_types.h -concat_string)
