***********************
MET Release Information
***********************

MET Release Notes
=================

When applicable, release notes are followed by the GitHub issue number which describes the bugfix,
enhancement, or new feature (`MET GitHub issues <https://github.com/dtcenter/MET/issues>`_).
Important issues are listed **in bold** for emphasis.

MET Version 13.0.0 Release Notes (YYYYMMDD)
-------------------------------------------

  .. dropdown:: Bugfixes

     * Fix Point-Stat, Grid-Stat, Plot-Point-Obs, and Point2Grid to print an error instead of exiting silently when the UGRID coordinates file or the point observation variable IDs are missing
       (`#3656 <https://github.com/dtcenter/MET/issues/3656>`_).
     * Apply the NetCDF compression level as intended in all MET tools that support it
       (`#3657 <https://github.com/dtcenter/MET/issues/3657>`_).
     * **Fix the UGRID reader to reject level strings that do not select a vertical level of a 3D variable instead of silently reading the lowest level**
       (`#3662 <https://github.com/dtcenter/MET/issues/3662>`_).

  .. dropdown:: Repository, build, and test

     * Add instructions for installing MET using Conda to the User's Guide
       (`#3296 <https://github.com/dtcenter/MET/issues/3296>`_).
     * Update the installation instructions to download the dependency bundle that matches the MET version being installed
       (`#3402 <https://github.com/dtcenter/MET/issues/3402>`_).
     * Link the GRIB2 code tables referenced in the configuration options chapter and remove links to the empty documentation index
       (`#3421 <https://github.com/dtcenter/MET/issues/3421>`_).

MET Version 13.0.0-rc2 Release Notes (20261211)
-----------------------------------------------

  .. dropdown:: Bugfixes

     * **Fix compile_MET_all.sh to patch NCEPLIBS-g2c so that it decodes GRIB2 data with 24-bit CCSDS compression correctly**
       (`#3399 <https://github.com/dtcenter/MET/issues/3399>`_).
     * Fix slow ASCII2NC, Point-Stat, and Ensemble-Stat processing caused by recompiling regular expressions
       (`#3580 <https://github.com/dtcenter/MET/issues/3580>`_).
     * Fix the GRIB1 reader so that Pcp-Combine does not match a file missing the requested field
       (`#3585 <https://github.com/dtcenter/MET/issues/3585>`_).
     * **Fix the GRIB1 and GRIB2 readers to reject reduced Gaussian grids instead of reading out of bounds**
       (`#3586 <https://github.com/dtcenter/MET/issues/3586>`_).
     * Fix compile_MET_all.sh to work around a GNU Fortran 14 and 15 defect that breaks compressed BUFR encoding in NCEPLIBS-bufr
       (`#3590 <https://github.com/dtcenter/MET/issues/3590>`_).
     * **Fix the regridding from an unstructured grid (UGRID) to use the closest cells**
       (`#3593 <https://github.com/dtcenter/MET/issues/3593>`_).
     * Fix TC-Stat to read the ``event_equal_lead`` configuration file option
       (`#3632 <https://github.com/dtcenter/MET/issues/3632>`_).
     * Fix Grid-Stat and Point-Stat to skip SEEPS points with missing climatology thresholds
       (`#3642 <https://github.com/dtcenter/MET/issues/3642>`_).

  .. dropdown:: Repository, build, and test

     * Correct the Appendix C descriptions of the SP_CORR, KT_CORR, ANOM_CORR, RPS, and CRPS statistics, and fix User's Guide lists that rendered as block quotes
       (`#3498 <https://github.com/dtcenter/MET/issues/3498>`_).

MET Version 13.0.0-rc1 Release Notes (20261116)
-----------------------------------------------

  .. dropdown:: Enhancements

     * **Generalize support for automated derivation of wind speed and direction and rotation of winds from grid to earth-relative**
       (`#1518 <https://github.com/dtcenter/MET/issues/1518>`_).
     * **Enhance area-weighted regridding and grid weighting to support centered grid boxes**
       (`#3178 <https://github.com/dtcenter/MET/issues/3178>`_).
     * **Add power spectra calculation capability to the Grid-Diag tool in MET**
       (`#3304 <https://github.com/dtcenter/MET/issues/3304>`_).
     * **Enhance Point-Stat and Grid-Stat to support more interpolation and smoothing methods for unstructured grids (UGRIDs)**
       (`#3334 <https://github.com/dtcenter/MET/issues/3334>`_).
     * **Enhance the point_weight_flag option to support kernel density estimation weighting**
       (`#3335 <https://github.com/dtcenter/MET/issues/3335>`_).
     * Add lookup tables for data types of MET output
       (`#3384 <https://github.com/dtcenter/MET/issues/3384>`_).
     * Enhance ``@value`` NetCDF dimension lookup logic to support negative values
       (`#3406 <https://github.com/dtcenter/MET/issues/3406>`_).
     * Improve Ensemble-Stat to more efficiently apply observation error corrections and perturbations
       (`#3426 <https://github.com/dtcenter/MET/issues/3426>`_).
     * **Enhance Grid-Stat and Ensemble-Stat to normalize the grid_weight_flag = AREA weights to the range 0 to 1**
       (`#3448 <https://github.com/dtcenter/MET/issues/3448>`_).
     * Rename MET configuration options to avoid names like ``warning`` and ``error``
       (`#3455 <https://github.com/dtcenter/MET/issues/3455>`_).
     * Enhance the GRIB2 library code to report unsupported GRIB2 data packing rather than segfaulting
       (`#3525 <https://github.com/dtcenter/MET/issues/3525>`_).

  .. dropdown:: Bugfixes

     * **Fix the Gaussian grid longitude spacing, which placed the last column on top of the first**
       (`#1257 <https://github.com/dtcenter/MET/issues/1257>`_).
     * Fix failures and warnings when compiling with clang
       (`#3291 <https://github.com/dtcenter/MET/issues/3291>`_).
     * Fix the NetCDF CF reader segfault when a dimension has no coordinate variable
       (`#3506 <https://github.com/dtcenter/MET/issues/3506>`_).
     * Fix six defects introduced by the SonarQube and static analysis cleanup commits
       (`#3509 <https://github.com/dtcenter/MET/issues/3509>`_).
     * Fix NetCDF CF convention support to read Stage IV precipitation files
       (`#3358 <https://github.com/dtcenter/MET/issues/3358>`_).
     * Fix MPAS UGRID support to correctly handle invalid latitude values
       (`#3381 <https://github.com/dtcenter/MET/issues/3381>`_).
     * Refine RPS library code to use centered probability bins
       (`#3396 <https://github.com/dtcenter/MET/issues/3396>`_).
     * Enable MPAS UGRID support to parse forecast lead time from diag files
       (`#3410 <https://github.com/dtcenter/MET/issues/3410>`_).
     * Fix Ensemble-Stat to skip observations when the observation error table lookup fails
       (`#3429 <https://github.com/dtcenter/MET/issues/3429>`_).
     * Fix NetCDF CF support to use a deterministic grid orientation when the coordinate variable checks fail
       (`#3443 <https://github.com/dtcenter/MET/issues/3443>`_).
     * Fix PB2NC so that derived HPBL output does not depend on which other stations are processed
       (`#3450 <https://github.com/dtcenter/MET/issues/3450>`_).
     * Fix Point2Grid to write the default output value for fields with no observations
       (`#3297 <https://github.com/dtcenter/MET/issues/3297>`_).
     * Fix the SEEPS category counts, marginal probabilities, and station density weighting
       (`#3465 <https://github.com/dtcenter/MET/issues/3465>`_).
     * Fix the PB2NC ``-dump`` segfault and reduce PB2NC compiler warnings
       (`#3468 <https://github.com/dtcenter/MET/issues/3468>`_).
     * Fix Stat-Analysis CNT statistics derived from SAL1L2 lines and from climatology bin mean partial sums
       (`#3478 <https://github.com/dtcenter/MET/issues/3478>`_).
     * **Fix Regrid-Data-Plane and Point2Grid to parse each -field command line option independently**
       (`#3499 <https://github.com/dtcenter/MET/issues/3499>`_).
     * **Fix observation error table parsing and lookup logic for Ensemble-Stat**
       (`#3545 <https://github.com/dtcenter/MET/issues/3545>`_).
     * **Fix TC-Diag to use the gridded data found when the -data file list does not line up with the track valid times**
       (`#3475 <https://github.com/dtcenter/MET/issues/3475>`_).
     * **Fix the Lambert Azimuthal Equal Area grid box area, which is scaled by the earth radius twice**
       (`#3541 <https://github.com/dtcenter/MET/issues/3541>`_).

  .. dropdown:: Repository, build, and test

     * Update the configuration files and modulefiles
       (`#3393 <https://github.com/dtcenter/MET/issues/3393>`_).
     * Remove R dependency from the MET unit test logic
       (`#3395 <https://github.com/dtcenter/MET/issues/3395>`_).
     * Upgrade MET to use METbaseimage version 13.0
       (`#3407 <https://github.com/dtcenter/MET/issues/3407>`_).
     * Enhance the documentation by correcting broken links and typos
       (`#3416 <https://github.com/dtcenter/MET/issues/3416>`_).
     * **Fix SonarQube findings for MET version 13.0.0**
       (`#3443 <https://github.com/dtcenter/MET/issues/3443>`_).
     * Update the SonarQube scanner so that the scan runs on Java 21 as required by the upgraded SonarQube server
       (`#3470 <https://github.com/dtcenter/MET/issues/3470>`_).
     * Fix the GRIB2 library code to compute the correct data index for scanning mode 160
       (`#3535 <https://github.com/dtcenter/MET/issues/3535>`_).
     * Fix MODE-TD compilation against netcdf-cxx4 version 4.3.2
       (`#3550 <https://github.com/dtcenter/MET/issues/3550>`_).
     * **Fix the compilation of the external libraries with the GNU 15 compilers, which select the C23 standard by default**
       (`#3306 <https://github.com/dtcenter/MET/issues/3306>`_).
     * **Fix the compilation of the PROJ and JASPER external libraries with CMake 4**
       (`#3518 <https://github.com/dtcenter/MET/issues/3518>`_).
     * Enhance the release Docker image workflow to push ``X.Y`` tags in addition to ``X.Y-latest``
       (`#3563 <https://github.com/dtcenter/MET/issues/3563>`_).
     * Enhance the Claude Code review workflow to provide more useful feedback and add a repository AGENTS.md
       (`#3566 <https://github.com/dtcenter/MET/issues/3566>`_).
     * Sanitize paths and replace ``system()`` calls for SonarQube S2076, S2083, and S8786
       (`#3515 <https://github.com/dtcenter/MET/issues/3515>`_).
     * Fix the SonarQube findings in the SEEPS library code
       (`#3569 <https://github.com/dtcenter/MET/issues/3569>`_).
     * Automate link checking with Sphinx
       (`METplus #3247 <https://github.com/dtcenter/METplus/issues/3247>`_).
     * Resolve blockers from the AF SonarQube quality gate scanner
       (METplus-Internal #68, `MET PR #3440 <https://github.com/dtcenter/MET/pull/3440>`_).

MET Version 13.0.0-beta2 Release Notes (20260508)
-------------------------------------------------

.. dropdown:: Enhancements


  * **Support @value notation and multiple vertical levels for UGRID NetCDF files**
    (`#3254 <https://github.com/dtcenter/MET/issues/3254>`_).
  * **Enhance Gen-Ens-Prod to support the Ensemble Agreement Scale (EAS) algorithm for calculating probabilities**
    (`#3294 <https://github.com/dtcenter/MET/issues/3294>`_).
  * Refine Regrid-Data-Plane to print warnings about missing fields rather than erroring out
    (`#3336 <https://github.com/dtcenter/MET/issues/3336>`_).
  * Improve the Python embedding handling of gridded data attributes since JSON does not serialize user defined objects like "cartopy.crs.LambertConformal"
    (`#3373 <https://github.com/dtcenter/MET/issues/3373>`_).

.. dropdown:: Bugfixes

  * Fix ASCII2NC to handle a wider range of NDBC bad data values
    (`#3342 <https://github.com/dtcenter/MET/issues/3342>`_).
  * Fix support for the "file_type" option in the PCP-Combine "sum" command
    (`#3353 <https://github.com/dtcenter/MET/issues/3353>`_).
  * Fix OpenMP 4.5 compilation errors from the GNU 8.5.0 compiler
    (`#3359 <https://github.com/dtcenter/MET/issues/3359>`_).
  * Fix Grid-Stat to correct the timing information of the SEEPS data written to the NetCDF matched pairs output file
    (`#3362 <https://github.com/dtcenter/MET/issues/3362>`_).
  * Fix TC-RMW to run on BEST tracks (and enhance TC-RMW to more flexibly match track points to gridded data)
    (`#3370 <https://github.com/dtcenter/MET/issues/3370>`_).
  * Fix NetCDF CF convention support to "false_easting" and "false_northing" for lambert conformal projections
    (`#3374 <https://github.com/dtcenter/MET/issues/3374>`_).

.. dropdown:: Repository, build, and test

  * Update MET's development environment to better support RRFS GRIB2 files
    (`#3337 <https://github.com/dtcenter/MET/issues/3337>`_).
  * Update MET's compilation script to support upgraded versions of the dependent libraries
    (`#3377 <https://github.com/dtcenter/MET/issues/3377>`_).

.. dropdown:: METbaseimage testing environment

  * Update METbaseimage to use Python version 3.14
    (`#61 <https://github.com/dtcenter/METbaseimage/issues/61>`_).


.. note::

  When using the **compile_MET_all.sh** script with this developmental
  release, download the appropriate dependency bundle, **tar_files.met-base-develop.tgz**, using
  *wget https://dtcenter.ucar.edu/dfiles/code/METplus/MET/installation/tar_files.met-base-develop.tgz*
  instead of **tar_files.tgz**. The standard **tar_files.tgz** is intended
  for stable releases and may not contain compatible versions of the
  required libraries.

MET Version 13.0.0-beta1 Release Notes (20260205)
-------------------------------------------------

.. dropdown:: Enhancements

  * Minimize the use of temporary files in Stat-Analysis
    (`#2698 <https://github.com/dtcenter/MET/issues/2698>`_).
  * Resolve runtime differences for different GNU/Intel optimization levels for PBL heights in PB2NC
    (`#3110 <https://github.com/dtcenter/MET/issues/3110>`_).
  * **Enhance Grid-Diag to compute mutual information**
    (`#3171 <https://github.com/dtcenter/MET/issues/3171>`_).
  * Enhance MET Python embedding and grid specification strings to support LAEA grids
    (`#3230 <https://github.com/dtcenter/MET/issues/3230>`_).
  * Resolve several SonarQube Reliability issues in MET's develop branch
    (`#3253 <https://github.com/dtcenter/MET/issues/3253>`_).
  * Refine handling of missing data for orographic corrections
    (`#3270 <https://github.com/dtcenter/MET/issues/3270>`_).
  * Enhance the MET tools to return consistent exit codes
    (`#3278 <https://github.com/dtcenter/MET/issues/3278>`_).
  * Enhance the "GEOG_MATCH" interpolation method to print a WARNING about missing topography and land/sea mask inputs
    (`#3285 <https://github.com/dtcenter/MET/issues/3285>`_).
  * Enhance Point2Grid to make the default output value configurable
    (`#3297 <https://github.com/dtcenter/MET/issues/3297>`_).
  * **Refine the logic for setting the default masking "FULL" grid in the MET tools**
    (`#3298 <https://github.com/dtcenter/MET/issues/3298>`_).
  * Enhance PB2NC and IODA2NC to set the "quality_mark_thresh" configuration option as an actual threshold
    (`#3307 <https://github.com/dtcenter/MET/issues/3307>`_).

.. dropdown:: Bugfixes

  * Fix the logic to apply "set_attr_grid" before "ShiftRight"
    (`#3255 <https://github.com/dtcenter/MET/issues/3255>`_).
  * Fix ASCII2NC hang when run with an empty input file
    (`#3266 <https://github.com/dtcenter/MET/issues/3266>`_).
  * Fix support for the "set_attr_grid" config option when defining the verification domain
    (`#3293 <https://github.com/dtcenter/MET/issues/3293>`_).
  * Fix dependency checks and compile flag defaults in compile_MET_all.sh
    (`#3317 <https://github.com/dtcenter/MET/issues/3317>`_).

.. dropdown:: Repository, build, and test

  * Deprecate and remove the "--enable-mode-graphics" configuration option and corresponding "plot_mode_field" utility
    (`#3322 <https://github.com/dtcenter/MET/issues/3322>`_).

.. dropdown:: METbaseimage testing environment

  * Replace deprecated pip install arguments
    (`METbaseimage #47 <https://github.com/dtcenter/METbaseimage/issues/47>`_).
  * Create new hardened and streamlined base image for METviewer
    (`METbaseimage #52 <https://github.com/dtcenter/METbaseimage/issues/52>`_).

MET Upgrade Instructions
========================

This section summarizes and highlights important changes to MET since version 12.2.0, including:

- Adding new or deprecating existing **tools**.
- Modifying **command line options**.
- Modifying **configuration file options**.
- Modifying existing **output file formats**, such as new or modified ASCII or NetCDF file
  formats.
- Changing existing **output data values** generated by MET, typically due to fixing bugs that
  were computing incorrect output.
- Any other relevant details needed to upgrade from the MET version 12.2.0 to 13.0.0.

MET Version 13.0.0 Upgrade Instructions
---------------------------------------

.. dropdown:: New or deprecated tools

  MET version 13.0.0 adds or removes the following tools:

  * The plot_mode_field utility to visualize the NetCDF output generated by the MODE tool
    has been deprecated and removed to reduce MET's external library dependencies, including
    the Cairo, Freetype, and Pixman libraries and the Ghostscript Fonts package. Users are
    encouraged to visualize the NetCDF output from MODE using the plot_data_plane utility
    and/or using functionality provided in `METplotpy <https://github.com/dtcenter/METplotpy>`_.

.. dropdown:: Command line option changes

  MET version 13.0.0 adds, modifies, or removes the following command line options:

  * Point2Grid adds a new "-default_value" command line option to override the default
    output grid value of bad data (NA or -9999).

.. dropdown:: Configuration file changes

  MET version 13.0.0 adds, modifies, or removes the following configuration options:

  * The PB2NC and IODA2NC "quality_mark_thresh" configuration file option can now be set as a
    threshold string or integer, as before.

    * When processing GDAS surface observations with PB2NC, consider setting
      "quality_mark_thresh = <=2||==9;" to retain high quality surface observations
      (1 and 2) plus those ignored by the data assimilation system (9).

    * While IODA2NC did previously set "quality_mark_thresh = 0;" in the configuration file,
      it was not actually applied by IODA2NC and no quality mark filtering was performed.
      Changing the default to "quality_mark_thresh = NA;", which always evaluates to true,
      maintains that earlier default behavior. However, changing this setting now applies
      the expected filtering logic.

  * Setting the mask grid to "FULL" has been removed from the default configuration files for
    Point-Stat, Grid-Stat, Pair-Stat, and Ensemble-Stat to produce more intuitive behavior.
    However, if no spatial masking region is requested in the configuration file, then the
    "FULL" grid will automatically be added, as noted in :numref:`config_options-mask`.

  * Point-Stat, Ensemble-Stat, and Pair-Stat configuration files

    * The existing "point_weight_flag" entry can now be set to "KDE" to request kernel density
      estimation weighting.

    * The "kde_ref_angle" numeric entry defines a reference angle when computing KDE weights.

    * The "write_weights" boolean entry instructs the tools to write output text files,
      one per verification task, containing the point weight values applied based on the
      "point_weight_flag" setting.

  * Grid-Diag configuration file

    * The "mask.grid" and "mask.poly" entries have changed from strings to arrays of strings
      to support the processing of multiple masking regions.

    * The "power_spectrum" dictionary is added to configure how missing data values should
      be handled when computing power spectra.

    * The new "output_flag" entry is a dictionary specifying the desired output types.

  * Gen-Ens-Prod configuration file

    * The "eas_prob" dictionary is added to configure the Ensemble Agreement Scale (EAS) algorithm.

    * The "ensemble_flag.eas" and "ensemble_flag.eas_width" entries are added to enable the
      writing of EAS output fields.

  * Ensemble-Stat configuration file

    * The "obs_error" dictionary is renamed to "obs_err", as described in
      :numref:`config_options-obs_err`, to avoid false positives when log files are scanned
      for words like "error". The old name is still supported but prints a warning and should
      be replaced. This applies both to the top-level entry and to entries set separately
      in each "obs.field" entry.

  * UGRID configuration files

    * The new optional "area_face" entry of "ugrid_metadata_map" specifies the variable name
      for the area of each UGRID cell. It is set to "areaCell" in the default MPAS configuration
      (UGridConfig_mpas) and is used by the AW_MEAN interpolation and regridding methods and the
      AREA and AREA_CNTR grid weighting. See :numref:`table_ugrid_metadata`.

  * Point-Stat and Grid-Stat configuration files

    * For UGRIDs, the "interp" methods other than NEAREST are now supported using the N closest
      grid cells, where N is the number of points defined by "width" and "shape" (the
      width x width closest cells for BILIN). Point-Stat supports MIN, MAX, MEDIAN, UW_MEAN,
      DW_MEAN, AW_MEAN, BILIN, BEST, and HiRA, and Grid-Stat supports MIN, MAX, MEDIAN, UW_MEAN,
      and AW_MEAN for smoothing. Setting "ugrid_max_distance_km" is recommended to skip the
      observations beyond the edge of a regional UGRID. It applies only to the closest cell, so
      it does not limit the N closest cells. See :ref:`ugrid_interpolation`.

    * For UGRIDs, the following settings, which were previously accepted, now result in an error
      when the configuration is processed: unsupported "interp" methods (for example, LS_FIT,
      GAUSSIAN, and the grid box corners), "topo_mask.interp" methods other than NEAREST, and,
      when Grid-Stat verifies directly on a UGRID, the NetCDF matched pairs output
      ("nc_pairs_flag", enabled by default), the Fourier decomposition ("fourier"), and the
      NBRCTC, NBRCTS, NBRCNT, GRAD, and DMAP output. The AREA and AREA_CNTR grid weighting and the
      AW_MEAN regridding method from a UGRID require "area_face", and the AW_MEAN_CNTR regridding
      method from a UGRID is not supported. See :ref:`ugrid_limitations`.

    * For UGRIDs, the "regrid" methods now use the N closest grid cells to each point of the
      verification grid, where N is the number of points defined by "width" and "shape" (4 for
      BILIN). Only the NEAREST, MIN, MAX, MEDIAN, UW_MEAN, DW_MEAN, BILIN, and AW_MEAN regridding
      methods are supported from a UGRID. The AW_MEAN_CNTR, BUDGET, FORCE, LS_FIT, MAXGAUSS,
      UPPER_LEFT, UPPER_RIGHT, LOWER_RIGHT, and LOWER_LEFT regridding methods, which were
      previously accepted, now result in an error. Setting "ugrid_max_distance_km" is
      recommended when regridding a regional UGRID to a larger verification grid, so that the
      points beyond its edge are bad data. See :ref:`ugrid_regridding`.

    * For UGRIDs, Point-Stat applies the restrictions on the "interp" methods only when it
      interpolates on the UGRID itself. When "regrid.to_grid" regrids the forecast to a
      structured grid, all of the "interp" methods for structured grids are available.

    * For UGRID variables with a vertical dimension, such as MPAS "theta", the "level" entry
      must select the vertical level using the NetCDF notation, either by index, as in
      "(0,*,3)", or by vertical coordinate value, as in "(@500,*)". Level strings which do not
      select a vertical level, such as "L3", "Z2", "P500", a bare number, or an empty string,
      previously read the first vertical level (index 0) silently, or found no data for "P"
      levels, and now result in an error. To reproduce the earlier output, replace them with
      the index of the first level, such as "(0,*,0)" for MPAS. The GRIB-style level strings
      still apply to files with one variable per level, such as "temperature_500hPa", and,
      other than "P" levels, to variables with no vertical dimension, such as "t2m". See
      :ref:`ugrid_levels`.

  * ConfigConstants configuration file

    * The "u_wind_field_name", "v_wind_field_name", "wind_speed_field_name", and "wind_direction_field_name"
      entries are comma-separated lists of field names to search when reading wind data needed to derive winds
      or rotate them from being grid-relative to earth-relative. See :numref:`PS_wind_rotation_derivation`
      for a description of wind rotation and derivation and :numref:`config_wind_field_names` for the
      corresponding configuration options.

.. dropdown:: Output format changes

  MET version 13.0.0 adds or modifies the following output file formats:

  * Grid-Diag output format

    * The new "mask" dimension, "mask_name" variable, and "mask_size" variable are added
      to support the processing of multiple masking regions.

    * Existing histogram variables are modified to include the "mask" dimension.

    * New information theory variables are added for "entropy", "joint_entropy", and
      "mutual_information".

    * A new power spectrum "wavenumber" dimension is added, along with "wavenumber" and
      "wavelength" variables. "power_spectrum" variables are written for each input,
      and "error_power_spectrum" variables contain the differences for multiple inputs.

  * Gen-Ens-Prod output format

    * Adds new output variables with names including "EAS" and "EAS_WIDTH" for the Ensemble
      Agreement Scale algorithm.

  * Grid-Stat and Ensemble-Stat NetCDF output format

    * For "grid_weight_flag = AREA", the "grid_weight" variable now contains the normalized
      weights in the range (0, 1] with units of "NA", rather than the grid box areas in km^2.
      The true grid box areas are written to the new "grid_area" variable, as described in MET
      `#3448 <https://github.com/dtcenter/MET/issues/3448>`_.

  * Point-Stat, Ensemble-Stat, and Pair-Stat output format

    * Setting "write_weights = TRUE" with "point_weight_flag" set to SID or KDE writes a new
      ASCII output file for each verification task, listing the point weight applied to each
      station. As described in MET
      `#3335 <https://github.com/dtcenter/MET/issues/3335>`_, these files are named
      "..._NAME_LEVEL_TYPE_point_weights.txt", where NAME and LEVEL are the forecast variable
      name and level for that task and TYPE is SID or KDE. No point weight files are written
      when "write_weights = FALSE", which is the default.

.. dropdown:: Output data changes

  MET version 13.0.0 modifies existing output data values in the following ways:

  * Ranked probability statistics found in the RPS line type and written by Ensemble-Stat and the
    HiRA algorithm of Point-Stat are modified slightly. As described in MET
    `#3396 <https://github.com/dtcenter/MET/issues/3396>`_, improvements to the RPS computation
    algorithm result in minor changes to the statistics.

  * Output regridded from Lambert Azimuthal Equal Area (LAEA) grids using the AW_MEAN
    interpolation method, or masked using the "AREA" grid weight option, changes slightly.
    As described in MET `#3178 <https://github.com/dtcenter/MET/issues/3178>`_, LAEA grid box
    areas were previously computed from a grid box centered on each grid point, unlike all
    other grid types, which used the grid box whose lower-left corner is that point. LAEA now
    follows the same convention as the other grid types. See the additional upgrade
    instructions below for details.

  * The grid box areas computed for LAEA grids are also corrected. As described in MET
    `#3541 <https://github.com/dtcenter/MET/issues/3541>`_, they were scaled by the square of
    the earth radius a second time, so every LAEA grid box area was about 40.7 million times
    too large. The error is the same for every grid box, so it cancels in the AW_MEAN
    interpolation weights and in the "AREA" grid weights, which MET version 13.0.0 normalizes
    by the maximum grid box area as described in MET
    `#3448 <https://github.com/dtcenter/MET/issues/3448>`_ below. The statistics are therefore
    unchanged, but the true areas now reported in the new "grid_area" variable of the Grid-Stat
    and Ensemble-Stat NetCDF output, and in the Debug(3) message naming the maximum grid box
    area, are smaller by that factor. In MET version 12.2.0 and earlier, where the "AREA"
    weights were not normalized, the inflated areas were used directly as the weights and did
    change the weighted cell counts.

  * Output regridded to lat/lon, rotated lat/lon, and Mercator grids using the AW_MEAN
    interpolation method changes along the western edge of regional grids, the eastern edge
    of Mercator grids, and the first column of global grids. As described in MET
    `#3178 <https://github.com/dtcenter/MET/issues/3178>`_, input grid points within half an
    output grid box of those edges were previously discarded rather than assigned to the
    nearest output grid box.

  * Point-Stat and Grid-Stat output for unstructured grids (UGRIDs) using interpolation or
    smoothing methods other than NEAREST changes. As described in MET
    `#3334 <https://github.com/dtcenter/MET/issues/3334>`_, these methods previously used the
    UGRID cells with neighboring indices rather than neighboring locations, and BILIN returned
    the value of the nearest cell. They now use the N closest cells. The "AREA" grid weight for
    UGRIDs, previously 0 for every cell, is now derived from the cell area, normalized as
    described in MET `#3448 <https://github.com/dtcenter/MET/issues/3448>`_.

  * Point-Stat and Grid-Stat output for forecasts or observations regridded from an
    unstructured grid (UGRID) using regridding methods other than NEAREST changes.
    As described in MET `#3593 <https://github.com/dtcenter/MET/issues/3593>`_, these methods
    previously combined UGRID cells with neighboring indices rather than neighboring
    locations. With the default "vld_thresh" of 0.5, MIN, MAX, MEDIAN, and UW_MEAN with a
    width of 3 or more produced bad data at every point, and BILIN and DW_MEAN returned the
    value of the nearest cell. They now use the N closest cells.

  * Output for Gaussian grids changes. As described in MET
    `#1257 <https://github.com/dtcenter/MET/issues/1257>`_, the longitude spacing was
    computed as 360/(Nx-1) rather than 360/Nx, which spread the Nx columns across Nx-1
    intervals instead of Nx. Each column was therefore placed east of its correct longitude
    by an amount growing to a full grid cell at the last column, which landed on the same
    meridian as the first. For a 512 column grid the spacing changes from 0.704501 to
    0.703125 degrees and the final column moves from 360.000000 to 359.296875. Any output
    regridded to or from a Gaussian grid changes accordingly, as does any grid box area
    computed for one, which previously overstated the global area by a factor of Nx/(Nx-1).

  * Point2Grid output changes for any requested field with no observations mapped to the
    output grid that follows a field that had them. As described in MET
    `#3297 <https://github.com/dtcenter/MET/issues/3297>`_, such a field was previously
    written using the preceding field's data, count, and mask values. It is now written
    using its own default output value, bad data unless the ``-default_value`` option says
    otherwise, with its count and mask values set to 0.

  * Ensemble-Stat output changes for users of the observation error logic. As described in MET
    `#3545 <https://github.com/dtcenter/MET/issues/3545>`_, three defects are fixed. An
    observation error table row filtering on the STATION_ID, PB_REPORT_TYPE, IN_REPORT_TYPE, or
    INSTRUMENT_TYPE column previously matched on the contents of a different column, so such
    rows did not filter as written. The HGT_RANGE column was compared against the observation
    level value and the PRS_RANGE column against the observation height, rather than the other
    way around. And the valid range of perturbed values was discarded whenever an entry was
    copied, which happens both as each row of a table file is read and as the configuration
    file settings are stored, so neither the MIN and MAX columns of the table nor the "min"
    and "max" entries of the "obs_err" dictionary had any effect. Statistics computed with
    observation error enabled therefore change for every user of the default table, which
    sets MIN to 0 for its WIND, HGT, and APCP rows.

  * Gridded data read from NetCDF files that follow the CF convention and use a polar
    stereographic grid mapping may change. As described in MET
    `#3358 <https://github.com/dtcenter/MET/issues/3358>`_, MET now reads data stored from
    north to south (negative y spacing), such as the NOAA Stage IV NetCDF precipitation
    files, and uses the "standard_parallel" attribute to define the grid's scale latitude.
    Grids and output for affected files, such as their orientation, may differ from previous
    versions.

  * Gridded data read from NetCDF files that follow the CF convention may also change when the
    latitude/longitude coordinate variables fail one of MET's checks. As described in MET
    `#3443 <https://github.com/dtcenter/MET/issues/3443>`_, MET writes a warning and continues
    when the coordinate variables do not match the dimension sizes, or when the latitudes or
    longitudes are not evenly spaced. On those two paths MET previously tested an uninitialized
    value when deciding whether to flip the grid from south to north, so the orientation was
    undefined. It is now deterministic and the grid is not flipped. Well-formed input, which
    produces neither warning, is unaffected.

  * PBL heights (HPBL) derived by PB2NC may change. As described in MET
    `#3450 <https://github.com/dtcenter/MET/issues/3450>`_, the PBL derived for a station
    previously could depend on which other stations were processed in the same run, because
    unused input records from one station's profile carried over into the next, and deep
    profiles read past the levels actually stored. The PBL derived for each station now
    depends only on that station's own observations.

  * The contents of the ASCII files written by the PB2NC "-dump" command line option are
    corrected. As described in MET `#3468 <https://github.com/dtcenter/MET/issues/3468>`_,
    MET version 12.2.0 and earlier wrote the mass and wind subsets of each PrepBUFR station
    report as separate reports and wrote the last report of each message type to the dump file
    for the next message type. Now the mass and wind subsets are combined into a single report,
    and each report is written to the dump file for its own message type.

  * Stat-Analysis summary jobs that use the "-derive" option to compute CNT statistics from
    SAL1L2 input lines now write output. As described in MET
    `#3478 <https://github.com/dtcenter/MET/issues/3478>`_, the anomaly partial sums were
    previously not read from SAL1L2 lines, so the derived anomaly statistics (e.g. ANOM_CORR,
    ANOM_CORR_UNCNTR, RMSFA, and RMSOA) were always bad data and no output was written.

  * The FOBAR and FOABAR columns of the SL1L2 and SAL1L2 output lines written by Point-Stat,
    Grid-Stat, and Pair-Stat for the climatology bin means (VX_MASK ending in "_BIN_MEAN")
    now contain the mean across bins. As described in MET
    `#3478 <https://github.com/dtcenter/MET/issues/3478>`_, these columns were previously
    always zero, so statistics derived from them, such as RMSE, PR_CORR, and ANOM_CORR,
    were incorrect.

  * TC-Diag output changes when the files listed in the **-data** command line option do not
    line up one-to-one with the track valid times. As described in MET
    `#3475 <https://github.com/dtcenter/MET/issues/3475>`_, TC-Diag previously discarded the
    gridded data it found for those valid times and reported the requested fields as missing.
    It now uses that data, regardless of the order of the file list.

  * For "grid_weight_flag = AREA", Grid-Stat and Ensemble-Stat now normalize the grid box
    areas to the range (0, 1] by dividing by the maximum grid box area in the verification grid,
    as described in MET `#3448 <https://github.com/dtcenter/MET/issues/3448>`_. As a result, the
    cell values in the CTC, MCTC, PCT, and NBRCTC line types change. The normal approximation
    confidence intervals computed from those weighted cell values also change, including those
    for HK, ODDS, LODDS, ORSS, EDS, SEDS, EDI, and SEDI in the CTS line type and for BRIER and
    BRIERCL in the PSTD line type. Previously, the large grid box area weights resulted in
    confidence intervals that were much too narrow. The statistics themselves are unchanged.

  * The ODFL, ODFH, OLFD, OLFH, OHFD, and OHFL columns of the SEEPS line type written by
    Point-Stat, Grid-Stat, Pair-Stat, and Stat-Analysis now contain the number of matched
    pairs, or grid points, in each off-diagonal forecast and observation category. As
    described in MET `#3465 <https://github.com/dtcenter/MET/issues/3465>`_, these columns
    previously contained weighted score sums that were always written as 0. The gridded
    forecast and observation categories were also swapped, which was not visible while the
    columns were always 0. These columns are informational only and are not used to compute
    any of the other SEEPS columns.

  * The PF1, PF2, PF3, PV1, PV2, PV3, and SEEPS columns of the SEEPS line type written by
    Point-Stat, Pair-Stat, and Stat-Analysis change. As described in MET
    `#3465 <https://github.com/dtcenter/MET/issues/3465>`_, the station density weights
    of :ref:`Rodwell et al., 2010 <Rodwell-2010>` were computed with the wrong angle formula,
    so every weight was 0 and the PF and PV columns were always written as 0. The weights are
    now computed using the same kernel density estimator as "point_weight_flag = KDE", and the
    SEEPS column reports the station density weighted mean score rather than the unweighted
    one. The MEAN_FCST and MEAN_OBS columns continue to report unweighted means and are
    unchanged, and the SEEPS_MPR line type is unchanged. See :numref:`PS_seeps_weighting`
    for a description of which weights apply to each column.

  * The PF1, PF2, PF3, PV1, PV2, PV3, and SEEPS columns of the SEEPS line type written by
    Grid-Stat change when any grid point has missing data or no climatology. As described in
    MET `#3465 <https://github.com/dtcenter/MET/issues/3465>`_, these columns were previously
    normalized by the full grid size rather than by the number of grid points with a valid
    SEEPS score. Output is unchanged when every grid point has a valid score.

  * Stat-Analysis "aggregate" and "aggregate_stat" jobs that write the SEEPS line type change
    accordingly. As described in MET
    `#3465 <https://github.com/dtcenter/MET/issues/3465>`_, Stat-Analysis also read the
    weighted MEAN_OBS value from the MEAN_FCST column when parsing SEEPS lines.

.. dropdown:: Additional upgrade instructions

  Recommendations when upgrading to MET version 13.0.0:

  * Users compiling MET with the *compile_MET_all.sh* script on a system whose C compiler
    defaults to the C23 standard, such as one providing GCC version 15 or later, should be
    aware that the script now compiles the external libraries with "-std=gnu17". Several of
    those libraries predate C23 and do not compile in the newer mode. The "MET_LIB_C_STANDARD"
    environment variable described in :numref:`Install_Required-libraries-and` requests a
    different standard, or disables this behavior entirely when set to "none". The script
    also sets "CMAKE_POLICY_VERSION_MINIMUM" so that the libraries built with CMake, which
    request compatibility with CMake versions older than 3.5, still configure with CMake 4.
    PROJ is now configured with its test suite, its curl support, and the "projsync" tool
    disabled, none of which MET uses, so building it no longer requires the libcurl
    development files and no longer installs the "projsync" executable.

  * Users reading winds from CF-compliant NetCDF files on projections for which rotation applies,
    such as Lambert conformal, polar stereographic, and Mercator, should check the "standard_name"
    attribute of their wind variables. Setting the "is_grid_relative" configuration option
    overrides the orientation determined from the file.

  * Regrid-Data-Plane and Point2Grid now parse each "-field" command line option independently.
    Previously these tools parsed every "-field" string into a single shared configuration object,
    which was never reset between fields, so any setting omitted from a later "-field" silently
    inherited the value given for an earlier one. Settings such as "convert", "censor_thresh",
    "censor_val", "set_attr_name", and the "GRIB2_*" record filters were affected. Users who
    passed multiple "-field" options to either tool, where at least one of them set a per-field
    option that the others did not, should expect their output to change, and should review any
    previously generated output for values that silently inherited a neighboring field's settings.

  * The "MET_OBS_ERROR_TABLE" environment variable is renamed to "MET_OBS_ERR_TABLE", and the
    default *share/met/table_files/obs_error_table.txt* file is renamed to *obs_err_table.txt*,
    as described in :numref:`met_obs_err_table`. The old environment variable name is still
    supported but prints a warning and should be replaced. User-defined observation error
    table files whose names begin with "obs_error" are still read.

  * MET version 13.0.0 adds the AW_MEAN_CNTR interpolation method and the AREA_CNTR grid weight
    option, which compute the area of the grid box **centered** on each grid point. The existing
    AW_MEAN and AREA options compute the area of the grid box whose **lower-left corner** is that
    point. Previously, Lambert Azimuthal Equal Area (LAEA) grids were the one exception to that
    convention, computing centered areas even for AW_MEAN and AREA. That inconsistency has been
    resolved, so AW_MEAN and AREA now behave the same way for LAEA grids as for all others.

  * Users regridding from or weighting LAEA grids who wish to reproduce output from MET version
    12.2.0 and earlier should switch from AW_MEAN to AW_MEAN_CNTR, and from AREA to AREA_CNTR.
    Note that AW_MEAN_CNTR is not simply the old behavior renamed. It also divides the weight of
    each input grid box among the output grid boxes it overlaps, so results will not match
    exactly. AW_MEAN_CNTR is the recommended method for area-weighted regridding regardless of
    grid type.

  * Users of all other grid types are unaffected by the LAEA change, since their grid box areas
    were already computed from the lower-left corner.

  * When the "MET_PYTHON_EXE" environment variable is set, MET now runs that Python executable
    directly rather than through a shell, as described in :numref:`pyembed-python-exe`. MET splits
    "MET_PYTHON_EXE" on whitespace and the Python embedding command on spaces, so values such as
    "/usr/bin/env python3" still work, but it no longer expands "~", environment variables such as
    "$HOME", or wildcards in either one, and it no longer honors quotes. Users whose
    "MET_PYTHON_EXE" setting or Python embedding commands relied on the shell for any of these
    should expand them when setting the value instead, for example "export
    MET_PYTHON_EXE=$HOME/miniconda3/bin/python3".
