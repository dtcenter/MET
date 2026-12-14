add_library(vx_bool_calc STATIC
    tokentype_to_string.cc
    tokentype_to_string.h
    make_program.cc
    make_program.h
    bool_calc.cc
    bool_calc.h
    token.cc
    token.h
    tokenizer.cc
    tokenizer.h
    token_stack.cc
    token_stack.h
)

target_include_directories(vx_bool_calc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_bool_calc PUBLIC
    vx_log
    vx_util
)

# Regenerated into the source tree by the met_regenerate_sources target
# (MET_DEVELOPMENT=ON only).
met_enum_to_string(token.h -concat_string -reverse)
