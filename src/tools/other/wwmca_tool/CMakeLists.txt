add_executable(wwmca_regrid
    gridhemisphere_to_string.cc
    gridhemisphere_to_string.h
    wwmca_regrid.cc
    af_file.cc
    af_file.h
    af_cp_file.cc
    af_cp_file.h
    af_pt_file.cc
    af_pt_file.h
    interp_base.cc
    interp_base.h
    wwmca_ref.cc
    wwmca_ref.h
    nc_output.cc
)

target_link_libraries(wwmca_regrid PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_statistics
    vx_util
    MET::netcdf
)

add_executable(wwmca_plot
    gridhemisphere_to_string.cc
    gridhemisphere_to_string.h
    wwmca_plot.cc
    af_file.cc
    af_file.h
    af_cp_file.cc
    af_cp_file.h
    af_pt_file.cc
    af_pt_file.h
    interp_base.cc
    interp_base.h
    wwmca_ref.cc
    wwmca_ref.h
)

target_link_libraries(wwmca_plot PRIVATE
    vx_cal
    vx_color
    vx_config
    vx_grid
    vx_log
    vx_math
    vx_nc_util
    vx_plot_util
    vx_ps
    vx_pxm
    vx_render
    vx_statistics
    vx_util
)

install(TARGETS wwmca_regrid wwmca_plot)

# Regenerated into the source tree by the met_regenerate_sources target
# (MET_DEVELOPMENT=ON only).
met_enum_to_string(wwmca_ref.h -concat_string)
