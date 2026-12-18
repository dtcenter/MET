


########################################################################


SERIES_ANALYSIS_EXEC = $(call met_exec,${CORE_DIR}/series_analysis/series_analysis)


########################################################################


   ##
   ##  series_analysis
   ##
   ##     prerequisites:
   ##


series_analysis: ${SERIES_ANALYSIS_EXEC}
	@ touch series_analysis


########################################################################


