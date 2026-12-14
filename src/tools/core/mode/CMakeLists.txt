add_executable(mode
    mode_usage.cc
    mode_frontend.cc
    mode_superobject.cc
    multivar_data.cc
    multivar_frontend.cc
    mode.cc
    combine_boolplanes.cc
    objects_from_netcdf.cc
    mode_ps_file.cc
    plot_engine.cc
    page_1.cc
    simple_objects.cc
    fcst_enlarge_page.cc
    obs_enlarge_page.cc
    cluster_page.cc
    overlap_page.cc
    mode_exec.cc
    combine_boolplanes.h
    mode_exec.h
    mode_frontend.h
    mode_ps_file.h
    mode_ps_table_defs.h
    mode_superobject.h
    mode_usage.h
    multivar_data.h
    multivar_frontend.h
    objects_from_netcdf.h
    simple_objects.hh
)

target_link_libraries(mode PRIVATE
    vx_bool_calc
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_plot_util
    vx_ps
    vx_pxm
    vx_regrid
    vx_render
    vx_shapedata
    vx_statistics
    vx_util
    MET::netcdf
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

if(MET_ENABLE_PYTHON)
  target_link_libraries(mode PRIVATE
      vx_python3_utils
  )
endif()

install(TARGETS mode)
