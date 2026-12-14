add_library(vx_seeps STATIC
    seeps.cc
    seeps.h
)

target_include_directories(vx_seeps PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_seeps PUBLIC
    vx_config
    vx_log
    vx_nc_util
    vx_util
    MET::netcdf
)
