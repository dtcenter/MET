add_library(vx_math STATIC
    viewgravity_to_string.cc
    viewgravity_to_string.h
    angles.cc
    angles.h
    hist.cc
    hist.h
    nint.cc
    nint.h
    nti.cc
    nti.h
    ptile.cc
    ptile.h
    pwl.cc
    pwl.h
    affine.cc
    affine.h
    math_constants.h
    is_bad_data.h
    trig.h
    legendre.cc
    legendre.h
    vx_vector.h
    vx_vector.cc
    vx_math.h
)

target_include_directories(vx_math PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_math PUBLIC
    vx_cal
    vx_log
)

# Regenerated into the source tree by the met_regenerate_sources target
# (MET_DEVELOPMENT=ON only).
met_enum_to_string(affine.h -concat_string)
