add_executable(make_mapfiles
    make_mapfiles.cc
)

target_link_libraries(make_mapfiles PRIVATE
    vx_gis
    vx_log
    vx_util
)

install(TARGETS make_mapfiles)
