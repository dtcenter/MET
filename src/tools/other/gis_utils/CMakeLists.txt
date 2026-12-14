add_executable(gis_dump_shp
    gis_dump_shp.cc
)

target_link_libraries(gis_dump_shp PRIVATE
    vx_gis
    vx_log
    vx_util
)

add_executable(gis_dump_shx
    gis_dump_shx.cc
)

target_link_libraries(gis_dump_shx PRIVATE
    vx_gis
    vx_log
    vx_util
)

add_executable(gis_dump_dbf
    gis_dump_dbf.cc
)

target_link_libraries(gis_dump_dbf PRIVATE
    vx_gis
    vx_log
    vx_util
)

install(TARGETS gis_dump_shp gis_dump_shx gis_dump_dbf)
