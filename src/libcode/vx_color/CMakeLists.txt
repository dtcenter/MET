add_library(vx_color STATIC
    color_parser_yacc.cc
    color_parser_yacc.h
    my_color_scanner.cc
    color.cc
    color.h
    color_list.cc
    color_list.h
    color_table.cc
    color_parser.h
    vx_color.h
)

target_include_directories(vx_color PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_color PUBLIC
    vx_log
    vx_math
    vx_util
)

# color_parser_yacc.cc and color_parser_yacc.h are generated from
# color_parser_yacc.yy by bison and committed, so building needs no bison.
# Regenerate them with the met_regenerate_sources target after changing the
# grammar.
met_bison_regenerate(color_parser_yacc.yy color_parser_yacc.cc color_parser_yacc.h color)
