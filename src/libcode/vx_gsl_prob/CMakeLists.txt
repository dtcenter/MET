add_library(vx_gsl_prob STATIC
    gsl_bvn.cc
    gsl_bvn.h
    gsl_cdf.cc
    gsl_cdf.h
    gsl_fft2d.cc
    gsl_fft2d.h
    gsl_randist.cc
    gsl_randist.h
    gsl_statistics.cc
    gsl_statistics.h
    gsl_wavelet2d.cc
    gsl_wavelet2d.h
    vx_gsl_prob.h
)

target_include_directories(vx_gsl_prob PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(vx_gsl_prob PUBLIC
    vx_log
    vx_math
    vx_util
    MET::gsl
)
