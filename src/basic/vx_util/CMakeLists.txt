add_library(vx_util STATIC
    ascii_table.cc
    ascii_table.h
    asciitablejust_to_string.cc
    asciitablejust_to_string.h
    ascii_header.cc
    ascii_header.h
    check_endian.cc
    check_endian.h
    comma_string.cc
    comma_string.h
    conversions.cc
    conversions.h
    data_line.cc
    data_line.h
    field_type.h
    grib_constants.cc
    grib_constants.h
    is_number.cc
    is_number.h
    crc_array.h
    ncrr_array.h
    int_array.h
    two_d_array.h
    long_array.cc
    long_array.h
    num_array.cc
    num_array.h
    thresh_array.cc
    thresh_array.h
    main.cc
    main.h
    make_path.cc
    make_path.h
    memory.cc
    memory.h
    normalize.cc
    normalize.h
    ordinal.cc
    ordinal.h
    roman_numeral.cc
    roman_numeral.h
    string_fxns.cc
    string_fxns.h
    substring.cc
    substring.h
    fix_float.cc
    fix_float.h
    command_line.cc
    command_line.h
    file_size.cc
    file_size.h
    file_exists.cc
    file_exists.h
    file_linecount.cc
    file_linecount.h
    filename_suffix.cc
    filename_suffix.h
    data_plane.cc
    data_plane.h
    data_cube.cc
    data_cube.h
    data_plane_util.cc
    data_plane_util.h
    interp_mthd.cc
    interp_mthd.h
    interp_util.cc
    interp_util.h
    two_to_one.cc
    two_to_one.h
    get_filenames.cc
    get_filenames.h
    util_constants.h
    bool_to_string.h
    empty_string.h
    polyline.h
    polyline.cc
    mask_poly.h
    mask_poly.cc
    mask_sid.h
    mask_sid.cc
    point_weight.h
    point_weight.cc
    read_fortran_binary.h
    read_fortran_binary.cc
    smart_buffer.h
    smart_buffer.cc
    vx_util.h
    CircularTemplate.h
    CircularTemplate.cc
    GridTemplate.h
    GridTemplate.cc
    GridPoint.h
    GridPoint.cc
    GridOffset.h
    GridOffset.cc
    observation.h
    observation.cc
    stat_column_defs.h
    handle_openmp.h
    handle_openmp.cc
    RectangularTemplate.h
    RectangularTemplate.cc
    bool_array.h
    ctrack.hpp
)

if(MET_ENABLE_PYTHON)
  target_sources(vx_util PRIVATE
      python_line.h
      python_line.cc
  )
endif()

target_include_directories(vx_util PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    # config.h, written by the top-level CMakeLists.txt in place of the one
    # ./configure writes; observation.h and util_constants.h include it
    ${PROJECT_BINARY_DIR}/include
)
target_compile_definitions(vx_util PUBLIC HAVE_CONFIG_H)

target_link_libraries(vx_util PUBLIC
    vx_cal
    vx_config
    vx_gsl_prob
    vx_log
    vx_math
    vx_nav
    $<$<BOOL:${MET_ENABLE_OPENMP}>:OpenMP::OpenMP_CXX>
)

if(MET_ENABLE_PYTHON)
  target_link_libraries(vx_util PUBLIC
      vx_python3_utils
      Python3::Python
  )
endif()

# Regenerated into the source tree by the met_regenerate_sources target
# (MET_DEVELOPMENT=ON only).
met_enum_to_string(ascii_table.h -concat_string)
