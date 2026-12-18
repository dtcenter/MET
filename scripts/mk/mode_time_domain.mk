


########################################################################


MTD_EXEC = $(call met_exec,${OTHER_DIR}/mode_time_domain/mtd)


########################################################################


   ##
   ##  mode_time_domain
   ##
   ##     prerequisites:
   ##


mode_time_domain: ${MTD_EXEC}
	@ touch mode_time_domain


########################################################################


