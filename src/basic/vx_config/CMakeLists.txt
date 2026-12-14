add_library(vx_config STATIC
    config.tab.cc
    config.tab.h
    my_config_scanner.cc
    configobjecttype_to_string.cc
    configobjecttype_to_string.h
    grdfiletype_to_string.cc
    grdfiletype_to_string.h
    celltype_to_string.cc
    celltype_to_string.h
    dictionary.cc
    dictionary.h
    config_file.cc
    config_file.h
    config_util.cc
    config_util.h
    temp_file.cc
    temp_file.h
    threshold.cc
    threshold.h
    idstack.cc
    idstack.h
    number_stack.cc
    number_stack.h
    builtin.cc
    builtin.h
    icode.cc
    icode.h
    calculator.cc
    calculator.h
    config_funcs.cc
    config_funcs.h
    data_file_type.h
    object_types.h
    scanner_stuff.h
    config_constants.h
    config_gaussian.h
    vx_config.h
)

target_include_directories(vx_config PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_config PUBLIC
    vx_cal
    vx_gsl_prob
    vx_log
    vx_math
    vx_util
)

# Regenerated into the source tree by the met_regenerate_sources target
# (MET_DEVELOPMENT=ON only).
met_enum_to_string(object_types.h -concat_string)
met_enum_to_string(data_file_type.h -concat_string -reverse)
met_enum_to_string(icode.h -concat_string -reverse)

# config.tab.cc and config.tab.h are generated from config.tab.yy by bison
# and committed, so building needs no bison. Regenerate them with the
# met_regenerate_sources target after changing the grammar.
met_bison_regenerate(config.tab.yy config.tab.cc config.tab.h config)
