add_library(vx_nc_util STATIC
    nc_var_info.cc
    nc_var_info.h
    nc_utils.cc
    nc_utils.h
    nc_utils_core.h
    nc_utils.hpp
    write_netcdf.cc
    write_netcdf.h
    grid_output.cc
    grid_output.h
    load_tc_data.cc
    load_tc_data.h
    nc_constants.h
    vx_nc_util.h
)

target_include_directories(vx_nc_util PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_nc_util PUBLIC
    vx_cal
    vx_config
    vx_data2d
    vx_data2d_nc_met
    vx_grid
    vx_log
    vx_math
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)
