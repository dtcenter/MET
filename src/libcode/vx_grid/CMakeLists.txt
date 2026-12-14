add_library(vx_grid STATIC
    earth_rotation.cc
    earth_rotation.h
    find_grid_by_name.cc
    find_grid_by_name.h
    grid_base.cc
    grid_base.h
    latlon_grid_defs.h
    latlon_grid.cc
    latlon_grid.h
    laea_grid_defs.h
    laea_grid.cc
    laea_grid.h
    lc_grid_defs.h
    lc_grid.cc
    lc_grid.h
    merc_grid_defs.h
    merc_grid.cc
    merc_grid.h
    gaussian_grid_defs.h
    gaussian_grid.cc
    gaussian_grid.h
    st_grid_defs.h
    st_grid.cc
    st_grid.h
    latlon_xyz.h
    latlon_xyz.cc
    rot_latlon_grid.cc
    rot_latlon_grid.h
    rng_azi_grid.cc
    rng_azi_grid.h
    goes_grid_defs.h
    goes_grid.cc
    goes_grid.h
    semilatlon_grid_defs.h
    semilatlon_grid.cc
    semilatlon_grid.h
    vx_grid.h
)

if(MET_ENABLE_UGRID)
  target_sources(vx_grid PRIVATE
      unstructured_grid.cc
      unstructured_grid.h
      unstructured_grid_defs.h
  )
endif()

target_include_directories(vx_grid PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_grid PUBLIC
    vx_geodesy
    vx_log
    vx_math
    vx_util
    vx_util_math
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

if(MET_ENABLE_UGRID)
  target_link_libraries(vx_grid PUBLIC
      MET::atlas
  )
endif()
