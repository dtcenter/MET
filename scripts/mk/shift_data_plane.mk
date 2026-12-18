


########################################################################


SHIFT_DATA_PLANE_EXEC = $(call met_exec,${OTHER_DIR}/shift_data_plane/shift_data_plane)


########################################################################


   ##
   ##  shift_data_plane
   ##
   ##     prerequisites:
   ##


shift_data_plane: ${SHIFT_DATA_PLANE_EXEC}
	@ touch shift_data_plane


########################################################################


