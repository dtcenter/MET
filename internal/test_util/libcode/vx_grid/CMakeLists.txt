add_executable(test_grid_area
    test_grid_area.cc
)

target_link_libraries(test_grid_area PRIVATE
    vx_grid
    vx_nav
    vx_util
)

if(MET_ENABLE_UGRID)
  add_executable(search_3d_kdtree
      search_3d_kdtree.cc
  )

  target_link_libraries(search_3d_kdtree PRIVATE
      vx_grid
      vx_log
      vx_nav
      vx_nc_util
      vx_util
      MET::atlas
      MET::netcdf
  )
endif()

if(MET_ENABLE_UGRID)
  add_executable(search_3d_kdtree_api
      search_3d_kdtree_api.cc
  )

  target_link_libraries(search_3d_kdtree_api PRIVATE
      vx_grid
      vx_log
      vx_nav
      vx_nc_util
      vx_util
      MET::atlas
      MET::netcdf
  )
endif()
