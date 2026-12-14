add_executable(modis_regrid
    modis_regrid.cc
    sat_utils.cc
    cloudsat_swath_file.cc
    data_plane_to_netcdf.cc
    data_averager.cc
    modis_file.cc
    cloudsat_swath_file.h
    data_averager.h
    data_plane_to_netcdf.h
    modis_file.h
    sat_utils.h
)

target_link_libraries(modis_regrid PRIVATE
    vx_cal
    vx_data2d
    vx_data2d_factory
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_util
    # MET::hdfeos brings in MET::hdf4 after libhdfeos, which needs it. Do not
    # also list MET::hdf4 here: CMake would keep that earlier position, and
    # GNU ld then drops libmfhdf before libhdfeos asks for it.
    MET::hdfeos
    MET::netcdf
)

install(TARGETS modis_regrid)
