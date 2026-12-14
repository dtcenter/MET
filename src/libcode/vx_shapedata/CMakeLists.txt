add_library(vx_shapedata STATIC
    moments.cc
    moments.h
    shape.h
    shapedata.cc
    shapedata.h
    set.cc
    set.h
    interest.cc
    interest.h
    mode_columns.h
    mode_field_info.cc
    mode_field_info.h
    mode_conf_info.cc
    mode_conf_info.h
    mode_input_data.h
    engine.cc
    engine.h
    ihull.cc
    ihull.h
    vx_shapedata.h
    mode_data_type.h
)

target_include_directories(vx_shapedata PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_shapedata PUBLIC
    vx_cal
    vx_color
    vx_config
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_math
    vx_util
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)
