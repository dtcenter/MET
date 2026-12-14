add_executable(test_velocity
    test_velocity.cc
)

# test_velocity reuses the mtd sources (src/tools/other/mode_time_domain)
if(TARGET mtd_objects)
  target_link_libraries(test_velocity PRIVATE mtd_objects)
else()
  message(WARNING "test_velocity needs mtd; set MET_ENABLE_MODE_TIME_DOMAIN=ON")
  set_target_properties(test_velocity PROPERTIES EXCLUDE_FROM_ALL ON)
endif()
