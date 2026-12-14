add_subdirectory(basic)
add_subdirectory(libcode)
add_subdirectory(tools)

# Several static libraries depend on each other in cycles, e.g.
# vx_util <-> vx_config, vx_nc_util <-> vx_data2d_nc_met and
# vx_stat_out <-> vx_analysis_util. CMake writes each cycle onto the link
# line LINK_INTERFACE_MULTIPLICITY times, which single-pass linkers such as
# GNU ld rely on; the default of 2 is not always enough.
foreach(group basic libcode)
  get_property(dirs DIRECTORY ${group} PROPERTY SUBDIRECTORIES)
  foreach(dir IN LISTS dirs)
    get_property(targets DIRECTORY "${dir}" PROPERTY BUILDSYSTEM_TARGETS)
    foreach(target IN LISTS targets)
      get_target_property(type ${target} TYPE)
      if(type STREQUAL "STATIC_LIBRARY")
        set_property(TARGET ${target} PROPERTY LINK_INTERFACE_MULTIPLICITY 3)
      endif()
    endforeach()
  endforeach()
endforeach()
