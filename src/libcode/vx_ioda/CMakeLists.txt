add_library(vx_ioda STATIC
    ioda.cc
    ioda.h
    ioda_data_conf_info.cc
    ioda_data_conf_info.h
    vx_ioda.h
)

target_include_directories(vx_ioda PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_ioda PUBLIC
    vx_analysis_util
    vx_cal
    vx_config
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_statistics
    vx_util
    MET::netcdf
)
