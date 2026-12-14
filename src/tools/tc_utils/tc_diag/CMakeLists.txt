add_executable(tc_diag
    tc_diag.cc
    python_tc_diag.cc
    tc_diag_conf_info.cc
    python_tc_diag.h
    tc_diag.h
    tc_diag_conf_info.h
)

target_link_libraries(tc_diag PRIVATE
    vx_cal
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_data2d_nc_met
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_python3_utils
    vx_regrid
    vx_series_data
    vx_tc_util
    vx_util
    MET::netcdf
    Python3::Python
)

install(TARGETS tc_diag)
