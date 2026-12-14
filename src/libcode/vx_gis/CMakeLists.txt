add_library(vx_gis STATIC
    shapetype_to_string.cc
    shapetype_to_string.h
    dbf_file.cc
    dbf_file.h
    shx_file.cc
    shx_file.h
    shp_file.cc
    shp_file.h
    shp_types.h
    shp_array.h
    shp_point_record.cc
    shp_point_record.h
    shp_poly_record.cc
    shp_poly_record.h
    vx_gis.h
)

target_include_directories(vx_gis PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_gis PUBLIC
    vx_cal
    vx_log
    vx_util
)

# Regenerated into the source tree by the met_regenerate_sources target
# (MET_DEVELOPMENT=ON only).
met_enum_to_string(shp_types.h -concat_string)
