add_library(vx_data2d STATIC
    leveltype_to_string.cc
    leveltype_to_string.h
    level_info.cc
    level_info.h
    var_info.cc
    var_info.h
    var_info_nc.cc
    var_info_nc.h
    var_info_pairs.cc
    var_info_pairs.h
    data_class.cc
    data_class.h
    data2d_utils.cc
    data2d_utils.h
    table_lookup.cc
    table_lookup.h
    mask_filters.cc
    mask_filters.h
    vx_data2d.h
)

target_include_directories(vx_data2d PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_data2d PUBLIC
    vx_cal
    vx_color
    vx_config
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_statistics
    vx_util
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

# Regenerated into the source tree by the met_regenerate_sources target
# (MET_DEVELOPMENT=ON only).
met_enum_to_string(level_info.h -concat_string -reverse)
