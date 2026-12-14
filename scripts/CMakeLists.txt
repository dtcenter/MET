# Install the R and Python scripts into <prefix>/share/met, matching
# scripts/Rscripts/**/Makefile.am and scripts/python/**/Makefile.am.

set(met_datadir "${CMAKE_INSTALL_DATADIR}/met")

install(DIRECTORY Rscripts
  DESTINATION "${met_datadir}"
  PATTERN "Makefile*" EXCLUDE
  PATTERN ".gitignore" EXCLUDE)

install(DIRECTORY python
  DESTINATION "${met_datadir}"
  PATTERN "Makefile*" EXCLUDE
  PATTERN ".git*" EXCLUDE
  PATTERN ".pylintrc" EXCLUDE
  PATTERN "__pycache__" EXCLUDE
  PATTERN "__init__.py" EXCLUDE)
