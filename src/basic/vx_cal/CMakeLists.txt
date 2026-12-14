add_library(vx_cal STATIC
    date_to_mjd.cc
    day_dif.cc
    day_of_week.cc
    doyhms_to_unix.cc
    is_dst.cc
    is_leap_year.cc
    mdyhms_to_unix.cc
    mjd_to_date.cc
    time_array.cc
    time_array.h
    time_strings.cc
    unix_to_mdyhms.cc
    unix_string.cc
    vx_cal.h
)

target_include_directories(vx_cal PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_cal PUBLIC
    vx_log
)
