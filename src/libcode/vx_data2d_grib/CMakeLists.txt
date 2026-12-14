add_library(vx_data2d_grib STATIC
    grib_classes.cc
    grib_classes.h
    grib_strings.cc
    grib_strings.h
    grib_utils.cc
    grib_utils.h
    var_info_grib.cc
    var_info_grib.h
    data2d_grib_utils.cc
    data2d_grib_utils.h
    data2d_grib.cc
    data2d_grib.h
    vx_data2d_grib.h
)

target_include_directories(vx_data2d_grib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_data2d_grib PUBLIC
    vx_cal
    vx_config
    vx_data2d
    vx_grid
    vx_log
    vx_math
    vx_util
)
