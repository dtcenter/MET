


########################################################################


REGRID_DATA_PLANE_EXEC = $(call met_exec,${OTHER_DIR}/regrid_data_plane/regrid_data_plane)


########################################################################


   ##
   ##  regrid_data_plane
   ##
   ##     prerequisites:
   ##


regrid_data_plane: ${REGRID_DATA_PLANE_EXEC}
	@ touch regrid_data_plane


########################################################################


