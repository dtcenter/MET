# enum_to_string writes the *_to_string.cc/.h files that are committed next
# to the headers whose enums they describe. It is only needed to regenerate
# them, so it is built in development mode only (MET_DEVELOPMENT=ON).
#
# Its parser is generated from enum_parser.yy at build time. The generated
# enum_parser.cc is not committed; the scanner (my_enum_scanner.cc) uses the
# committed token definitions in enum.tab.h instead of a generated header.

bison_target(enum_parser enum_parser.yy "${CMAKE_CURRENT_BINARY_DIR}/enum_parser.cc"
  COMPILE_FLAGS "-y")

add_executable(enum_to_string
  ${BISON_enum_parser_OUTPUT_SOURCE}
  code.cc
  code.h
  enum.tab.h
  enum_to_string.cc
  enum_to_string.h
  info.cc
  info.h
  my_enum_scanner.cc
  scope.cc
  scope.h
)
target_include_directories(enum_to_string PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(enum_to_string PRIVATE
  COPYRIGHT_DIR="${PROJECT_SOURCE_DIR}/data")
target_link_libraries(enum_to_string PRIVATE vx_cal vx_log)

# installed in development mode, as configure does
install(TARGETS enum_to_string)
