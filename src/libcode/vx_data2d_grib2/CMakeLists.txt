add_library(vx_data2d_grib2 STATIC
    var_info_grib2.cc
    var_info_grib2.h
    data2d_grib2.cc
    data2d_grib2.h
)

target_include_directories(vx_data2d_grib2 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_data2d_grib2 PUBLIC
    vx_cal
    vx_config
    vx_data2d
    vx_data2d_grib
    vx_grid
    vx_log
    vx_math
    vx_util
    MET::g2c
)
