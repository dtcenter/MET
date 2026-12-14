# Install the data files into <prefix>/share/met, matching the *_DATA lists
# in data/**/Makefile.am. sample_fcst, sample_obs, python and wrappers are
# test inputs that make does not install either.

set(met_datadir "${CMAKE_INSTALL_DATADIR}/met")

install(FILES version.txt DESTINATION "${met_datadir}")

install(DIRECTORY climo colortables config poly ps table_files tc_data
  DESTINATION "${met_datadir}"
  PATTERN "Makefile*" EXCLUDE
  PATTERN ".gitignore" EXCLUDE
  PATTERN "met_column_types.json" EXCLUDE)

# data/map: only the *_data files; not figure/ or README.md
install(DIRECTORY map
  DESTINATION "${met_datadir}"
  FILES_MATCHING PATTERN "*_data"
  PATTERN "figure" EXCLUDE)
