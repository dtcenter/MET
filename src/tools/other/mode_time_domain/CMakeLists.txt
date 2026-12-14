# Everything but main() goes in an object library, which
# internal/test_util/tools/other/mode_time_domain/test_velocity also links.
add_library(mtd_objects OBJECT
    mtdfiletype_to_string.cc
    mtdfiletype_to_string.h
    3d_moments.cc
    3d_moments.h
    2d_moments.cc
    2d_moments.h
    fo_node.cc
    fo_node.h
    fo_node_array.cc
    fo_node_array.h
    fo_graph.cc
    fo_graph.h
    mtd_config_info.cc
    mtd_config_info.h
    mtd_file_base.cc
    mtd_file_base.h
    mtd_file.h
    mtd_file_float.cc
    mtd_file_float.h
    mtd_file_int.cc
    mtd_file_int.h
    mtd_read_data.cc
    mtd_read_data.h
    3d_att.cc
    3d_att.h
    3d_txt_header.h
    3d_att_single_array.cc
    3d_att_single_array.h
    3d_att_pair_array.cc
    3d_att_pair_array.h
    2d_att.cc
    2d_att.h
    2d_att_array.cc
    2d_att_array.h
    3d_conv.cc
    3d_pair_columns.h
    3d_single_columns.h
    2d_columns.h
    mtd_txt_output.cc
    mtd_txt_output.h
    mtd_nc_output.cc
    mtd_nc_output.h
    mtd_nc_defs.h
    interest_calc.cc
    interest_calc.h
    mtd_partition.cc
    mtd_partition.h
    mm_engine.cc
    mm_engine.h
)

target_link_libraries(mtd_objects PUBLIC
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_nc_met
    vx_grid
    vx_log
    vx_math
    vx_nav
    vx_nc_util
    vx_pxm
    vx_regrid
    vx_statistics
    vx_util
    MET::netcdf
)

target_include_directories(mtd_objects PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(mtd mtd.cc)
target_link_libraries(mtd PRIVATE mtd_objects)

install(TARGETS mtd)

# Regenerated into the source tree by the met_regenerate_sources target
# (MET_DEVELOPMENT=ON only).
met_enum_to_string(mtd_file_base.h -concat_string -reverse)
