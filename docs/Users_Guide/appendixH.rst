.. _appendixH:

*****************************
Appendix H Unstructured Grids
*****************************

Introduction
============

METv12.0.0+ includes limited support for using datasets on unstructured grids (UGRIDs) in the PointStat and GridStat tools. This support includes verifying UGRID forecasts against point observations (PointStat), verifying UGRID forecasts regridded to a structured grid against gridded observations on a structured grid (GridStat), and verifying UGRID forecasts against UGRID observations on the same UGRID (GridStat). The implementation of UGRID support in METv12.0.0+ provides a mechanism for a user to describe the topology of their unstructured grid. Thus far, development to support datasets on unstructured grids has been driven by the LFRic (“elfrick”) NWP model (:ref:`Adams et al. 2019 <Adams-2019>`), and the Model for Prediction Across Scales (MPAS) NWP model (:ref:`Skamarock et al., 2012 <Skamarock-2012>`). However, the support for unstructured grids was implemented in such a way that additional unstructured grids can be utilized, with the appropriate mapping of the user's topology to the elements that MET requires.

Unstructured Grid Files
=======================

Support for UGRID files in NetCDF format is provided. MET will attempt to auto-detect UGRID files. If the file is CF-compliant and the “Conventions” global attribute is “UGRID” or “MPAS”, or if the global attribute “mesh_spec” is present, MET recognizes the file as a UGRID file. If the user is not using a supported UGRID, or a UGRID file that does not contain the required global attributes for autodetection, the user should set the **file_type** configuration entry to **NETCDF_UGRID**. In some cases, the UGRID topology is provided in an ancillary file separate from forecast variables. This is controlled via the **ugrid_coordinates_file** configuration entry. This file is checked first, and then the UGRID data file. If the same elements are found in both files, the information from the data file takes precedence, and thus it is recommended to leave **ugrid_coordinates_file** unset if all required elements are found in the data file. If both a data and coordinates file are provided, the shape of the latitude and longitude dimensions are cross-referenced as a limited enforcement measure that the coordinates file and data file belong to the same UGRID.

Required Unstructured Grid Metadata
===================================

To correctly parse the UGRID topology, MET needs the following information that must be contained within the UGRID coordinates file or the UGRID data file. It is often the case that the variable names for these elements differ between UGRIDs. If the user is not using one of the supported UGRIDs, they will need to define the **ugrid_metadata_map** in a custom configuration file that they provide on the command line using the **-ugrid_config** command line argument, which tells MET the variable names that correspond to the following elements:

.. _table_ugrid_metadata:

.. list-table:: Required UGRID Metadata
  :widths: auto
  :header-rows: 1

  * - Metadata Map Key
    - Description
    - Required
  * - dim_face
    - Dimension name for UGRID cells
    - Required
  * - lat_face
    - Coordinate variable name for the latitude of each UGRID cell
    - Required
  * - lon_face
    - Coordinate variable name for the longitude of each UGRID cell
    - Required
  * - dim_time
    - Dimension name for the time coordinate
    - Required
  * - time
    - Coordinate variable for valid time
    - Required
  * - init_time
    - Coordinate variable for initialization time (used to compute the lead time)
    - Optional
  * - dim_vert
    - Dimension name for the vertical coordinate, if present
    - Optional
  * - vert_face
    - Coordinate variable name for the vertical coordinate
    - Optional
  * - area_face
    - Variable name for the area of each UGRID cell (e.g. "areaCell" for MPAS), in m\ :sup:`2` or km\ :sup:`2` as given by its "units" attribute (m\ :sup:`2` if missing). It is used as the weight for the AW_MEAN interpolation method (see :ref:`ugrid_interpolation`), the AREA and AREA_CNTR grid weighting (**grid_weight_flag**), and the AW_MEAN regridding method. See :ref:`ugrid_limitations` for the behavior without it.
    - Optional

Unstructured Grid Configuration Entries
=======================================

In the PointStat and GridStat config files, a user can control aspects of the UGRID capability. Since the UGRID support in MET is optional, these items are not included in the default MET config files. If the user requires modification for any of the following, they must add them to their MET config file.

ugrid_dataset
-------------

If the UGRID dataset is supported by MET, then this item is set to the string identifying the UGRID. Currently supported ugrid_dataset options include “lfric”, and “mpas”. If this item is not set, the user must provide a separate UGRID configuration file on the command line using the **-ugrid_config** command line argument.

ugrid_max_distance_km
---------------------

This is the maximum distance in kilometers from a location to the center of its closest UGRID cell for that location to be on the UGRID. The location is the point observation for PointStat, and each point of the verification grid when regridding from a UGRID (see :ref:`ugrid_regridding`). If the closest cell is farther than this distance, the location is off the UGRID: the observation is not used for verification, and the regridded point is set to bad data. If left unspecified, every location is matched to its closest cell, regardless of how far apart they are.

This distance decides only whether a location is on the UGRID. It does not limit which cells are used by the interpolation, smoothing, and regridding methods which use more than one UGRID cell (see :ref:`ugrid_interpolation`). When the closest cell is within this distance, all N closest cells are used, however far away the others are. GridStat smoothing is therefore not affected, since the closest cell of each cell is the cell itself.

Setting this distance is recommended when the UGRID covers only part of the observation domain, or when regridding a regional UGRID to a verification grid which extends beyond its edge. Otherwise, the observations and points beyond the edge of the UGRID are matched to the cells along that edge. A distance a little less than the spacing between neighboring cell centers, such as 0.75 times that spacing, keeps the locations inside the UGRID, and it works for any interpolation width. Since the distance is measured to the center of the closest cell, the locations just beyond the edge of the UGRID, within this distance of the center of an edge cell, are still on the UGRID. Only the locations farther beyond the edge are rejected. On a mesh with variable resolution, base it on the largest cells.

ugrid_coordinates_file
----------------------

The absolute path to the ancillary NetCDF file that describes the UGRID topology. This file is checked for the required UGRID metadata first, and the data file is checked second and takes precedence over this file if the same elements are found in both files.

ugrid_metadata_map
------------------

The mapping dictionary which allows a user to specify the variable names of the required UGRID topology elements that are required by MET. For "lfric" and "mpas", **ugrid_metadata_map** comes pre-configured with MET and a user can simply set **ugrid_dataset**. Otherwise, the user must create a separate UGRID configuration file containing the **ugrid_metadata_map** containing the elements from :numref:`table_ugrid_metadata` and provide it on the command line using the **-ugrid_config** command line argument.

.. _ugrid_levels:

Requesting Vertical Levels
==========================

How the **level** entry of a field is interpreted depends on how the UGRID data file stores its vertical levels.

**Variables with a vertical dimension.** When a variable has a vertical dimension (**dim_vert**) with more than one level, such as MPAS **theta(Time, nCells, nVertLevels)** or LFRic **u_in_w3(pressure, dim1)**, the level must select one of its vertical levels using the NetCDF notation in parentheses. Give one entry for each dimension of the variable, in the order they appear in the file: the time index for the time dimension, **\*** for the cell dimension, and the vertical level for the vertical dimension. The vertical level may be given in either of two ways:

* As a 0-based index, such as **"(0,*,3)"** for the fourth level of MPAS **theta** or **"(21,*)"** for the twenty-second level of LFRic **u_in_w3**.
* As a value of the vertical coordinate, prefixed with **@**, such as **"(@500,*)"** for the level of LFRic **u_in_w3** whose pressure is 500. This requires the vertical coordinate variable (**vert_face**) to be present in the data file or the coordinates file.

The GRIB-style level strings (such as **"P500"**, **"Z2"**, or **"L3"**), a bare number (such as **"3"**), an empty level string (**""**), a level in parentheses which leaves out the vertical dimension (such as **"(0,*)"** for MPAS **theta**), and **\*** for the vertical dimension do not select a vertical level of such a variable. They result in an error which names the variable, its vertical dimension and number of levels, and the notation to use instead. For example:

.. code-block:: none

  ERROR  : MetUGridDataFile::data_plane() -> the requested field "theta/L3" does not select one of the 55 vertical levels of "theta" (dimension "nVertLevels"). Request the vertical index k as level = "(0,*,k)".

**One variable per vertical level.** Some files store each vertical level as a separate two-dimensional variable whose name ends with the level, such as the MPAS diagnostics **temperature_500hPa** and **temperature_925hPa**. For these, set **name** to the beginning of the variable name and give the level as a GRIB-style level string. The number in the level string is matched to the number in the variable name, so **name = "temperature"** with **level = "P500"**, **"L500"**, or **"Z500"** reads **temperature_500hPa**.

**Variables without a vertical dimension.** For a variable with no vertical dimension, such as MPAS **t2m(Time, nCells)**, the level string does not select the data and is used only to label the output. For example, **name = "t2m"** with **level = "Z2"** reads **t2m** and labels the output Z2. Any level may be given except a GRIB-style pressure level: **level = "P500"** finds no data for **t2m**, since a pressure level is matched only to variables stored one per level, as described above.

Only a single vertical level can be requested for each field. A range of levels, such as **"P1000-500"**, **"L1-3"**, or **"(0,*,1:3)"**, results in an error.

The following PointStat forecast fields read the fourth model level of **theta** from an MPAS output file:

.. code-block:: none

  fcst = {
     field = [
        { name = "theta"; level = "(0,*,3)"; }
     ];
  }

The following read **u_in_w3** from an LFRic file on pressure levels, the first by index and the second by value. The **set_attr_level** entry gives the output a level which is more meaningful than the NetCDF notation:

.. code-block:: none

  fcst = {
     field = [
        { name = "u_in_w3"; level = "(21,*)";   set_attr_level = "P500"; },
        { name = "u_in_w3"; level = "(@850,*)"; set_attr_level = "P850"; }
     ];
  }

.. note::

  Prior to version 13.0.0, a level string which did not select a vertical level of a variable with a vertical dimension, such as **"L3"** or an empty level string for MPAS **theta**, silently read the first vertical level (index 0) instead of resulting in an error, and a GRIB-style pressure level such as **"P500"** failed with a message that no data was found. Configurations which relied on this must request the vertical level explicitly, for example **"(0,*,0)"** for the first MPAS model level.

.. _ugrid_interpolation:

Unstructured Grid Interpolation
===============================

The cells of a UGRID are not arranged in rows and columns, so the interpolation and smoothing methods that use more than one point are computed from the N cells closest to the target location instead of the box or circle of grid points around it on a structured grid. The target location is the point observation for PointStat and the center of each UGRID cell for GridStat smoothing. The closest cells are found from the cell centers using a k-d tree. When **ugrid_max_distance_km** is set, the target location is used only if its closest cell is within that distance, and then all N closest cells are used.

The number of cells, N, is the number of points defined by the **interp.type.width** and **interp.shape** entries, as it is for a structured grid. For example, a width of 3 with a SQUARE shape uses the 9 closest cells, a width of 5 with a SQUARE shape uses the 25 closest cells, and a width of 5 with a CIRCLE shape uses the 13 closest cells. This number is written to the INTERP_PNTS output column. The BILIN method uses the width x width closest cells, which is 4 since the width of BILIN is always 2. The **interp.vld_thresh** entry applies to the N cells, so it is the fraction of the N cells holding valid data that must meet the threshold.

Since N is a number of cells rather than a distance, the area covered by the N closest cells depends on the resolution of the UGRID. On a mesh with variable resolution, such as a regionally refined MPAS mesh, the same width covers a smaller area where the cells are small and a larger area where they are large. The N closest cells are used however far they lie from the target location, so choose the width with the resolution of the UGRID in mind.

.. list-table:: Interpolation Methods for Unstructured Grids
  :widths: auto
  :header-rows: 1

  * - Method
    - Description
    - PointStat
    - GridStat
  * - NEAREST
    - Value of the closest cell
    - Yes
    - Yes
  * - MIN, MAX, MEDIAN
    - Minimum, maximum, or median of the N closest cells
    - Yes
    - Yes
  * - UW_MEAN
    - Unweighted average of the N closest cells
    - Yes
    - Yes
  * - AW_MEAN
    - Average weighted by the cell area (**area_face**). Without the cell area, the cells are weighted equally (same as UW_MEAN) and a warning is printed.
    - Yes
    - Yes
  * - DW_MEAN
    - Average weighted by distance\ :sup:`-2`. If the target location is within 1 meter of a cell center, the value of that cell is used.
    - Yes
    - No
  * - BILIN
    - Bilinear interpolation (see below)
    - Yes
    - No
  * - BEST
    - Value among the N closest cells that is closest to the observation value
    - Yes
    - No
  * - HiRA (NBRHD)
    - The N closest cells are used as the HiRA neighborhood (**hira** dictionary)
    - Yes
    - No

For BILIN, MET fits the bilinear surface v = a + b*x + c*y + d*x*y through the closest cells by least squares, where x and y are the east and north distances (km) of each cell center from the target location on the local tangent plane, and uses the value of the surface at the target location (a). For the 4 corners of a grid box aligned to the east and north directions, this is the standard bilinear interpolation. If the cross term (d) can not be determined, for example with only 3 valid cells, a plane v = a + b*x + c*y is fitted instead, which is the barycentric interpolation for 3 cells. If neither can be fitted (for example, when the cells lie along a line), the result is bad data. Since the closest cells do not always surround the target location, the fitted surface may extrapolate. The result is therefore limited to the range of the cell values, as the bilinear interpolation of a structured grid is.

DW_MEAN and BILIN are not supported for GridStat smoothing since the closest cell of each cell is the cell itself, and BEST is not supported since there is no observation value to match. The LS_FIT, UPPER_LEFT, UPPER_RIGHT, LOWER_RIGHT, LOWER_LEFT, GAUSSIAN, MAXGAUSS, and GEOG_MATCH methods rely on the structure of a regular grid and are not supported for UGRIDs. Requesting an unsupported method results in an error when the configuration is processed.

The following PointStat example uses the 9 closest cells of each observation, and skips the observations whose closest cell is farther than 20 km:

.. code-block:: none

  interp = {
     vld_thresh = 1.0;
     shape      = SQUARE;
     type = [
        { method = NEAREST; width = 1; },
        { method = UW_MEAN; width = 3; },
        { method = AW_MEAN; width = 3; },
        { method = BILIN;   width = 2; }
     ];
  }

  ugrid_dataset          = "mpas";
  ugrid_max_distance_km  = 20;

.. _ugrid_regridding:

Regridding from an Unstructured Grid
====================================

When **regrid.to_grid** regrids a UGRID to a structured verification grid, the value at each point of the verification grid is computed from the N cells closest to that point, in the same way as the interpolation described above. N is the number of points defined by **regrid.width** and **regrid.shape**, or 4 for BILIN, and **regrid.vld_thresh** applies to the N cells. Points of the verification grid whose closest cell is farther than **ugrid_max_distance_km** are set to bad data. Otherwise, all N closest cells are used.

.. list-table:: Regridding Methods from Unstructured Grids
  :widths: auto
  :header-rows: 1

  * - Method
    - Description
  * - NEAREST
    - Value of the closest cell (width = 1)
  * - MIN, MAX, MEDIAN
    - Minimum, maximum, or median of the N closest cells
  * - UW_MEAN
    - Unweighted average of the N closest cells
  * - DW_MEAN
    - Average of the N closest cells weighted by distance\ :sup:`-2`
  * - BILIN
    - Least-squares bilinear fit through the 4 closest cells, as described for the BILIN interpolation method above
  * - AW_MEAN
    - Average of the cells which fall inside each verification grid box, weighted by the cell area (width = 1). It requires **area_face** in the **ugrid_metadata_map**.

The AW_MEAN_CNTR, BUDGET, FORCE, LS_FIT, MAXGAUSS, UPPER_LEFT, UPPER_RIGHT, LOWER_RIGHT, and LOWER_LEFT regridding methods rely on the structure of a regular grid and are not supported from a UGRID. Requesting one of them results in an error when the UGRID data is regridded.

In PointStat, the restrictions on the interpolation methods listed in :ref:`ugrid_interpolation` apply only when interpolating on the UGRID itself (**regrid.to_grid = NONE** or **FCST**). When the forecast is regridded to a structured grid, the interpolation to the observation locations is done on that grid, and all of the interpolation methods for structured grids are available.

.. note::

  Prior to version 13.0.0, regridding from a UGRID did not use the closest cells. Methods with a width greater than 1 combined cells which are adjacent in the file rather than close to each other, BILIN returned the value of the closest cell, and the unsupported methods listed above did not result in an error. Regridded values from a UGRID therefore differ from those of earlier versions for every method other than NEAREST.

.. _ugrid_limitations:

Unstructured Grid Limitations
=============================

We anticipate expanding the UGRID capabilities in MET in the near future. Until then, users are encouraged to be mindful of the following limitations:

1. In GridStat, verifying directly on a UGRID (**regrid.to_grid = NONE**) is supported only when the forecast and observation are on the same UGRID, and with the following restrictions:

   * The NetCDF matched pairs output is not supported. Set **nc_pairs_flag = FALSE**, since it is enabled by default.
   * The Fourier decomposition (**fourier**) is not supported. Leave **fourier.wave_1d_beg** and **fourier.wave_1d_end** empty (the default).
   * The neighborhood statistics (NBRCTC, NBRCTS, NBRCNT), gradients (GRAD), and distance maps (DMAP) rely on the structure of a regular grid and are not supported. Set them to NONE in **output_flag** (the default).

   GridStat checks these settings after determining the verification grid and exits with an error, before writing any output, if any of them is requested for a UGRID.

   Otherwise, the UGRID (either forecast, obs, or both) must be regridded to a structured verification grid prior to verification being performed. In most cases, gridded observations are on a structured grid and so the users are encouraged to regrid their UGRID forecast to the structured observation grid. The user is referred to :ref:`appendixB` for guidance on defining a structured verification grid, being mindful that the regridding can be slow for large verification grids. For Point-Stat, evaluation occurs by interpolating UGRID data directly to observation point locations and does not require regridding.

2. Data at cell edges are currently not supported, only those variables which have data at the cell centers are supported. Users should note in particular that wind components that are typically derived using data at cell edges are currently unsupported.

3. The interpolation and smoothing methods supported for UGRIDs are listed in :ref:`ugrid_interpolation`, and the regridding methods in :ref:`ugrid_regridding`. In PointStat, when the land/sea mask (**land_mask**) or topography (**topo_mask**) is enabled, only the NEAREST method is supported for both **interp** and **topo_mask.interp**, since the surface interpolation does not yet use the closest cells.

4. The area of the UGRID cells is available only when **area_face** is defined in the **ugrid_metadata_map** (see :numref:`table_ugrid_metadata`). Without it:

   * **grid_weight_flag** = AREA or AREA_CNTR results in an error.
   * The AW_MEAN regridding method from a UGRID results in an error.
   * The AW_MEAN interpolation method uses equal weights (same as UW_MEAN) and prints a warning.

5. The cell area of a UGRID is the area of the cell itself, so the centered variants are not distinct: **grid_weight_flag** = AREA_CNTR is identical to AREA. The AW_MEAN_CNTR regridding method is not supported from a UGRID and results in an error (see :ref:`ugrid_regridding`), since it computes the extent of each input grid box from the neighboring grid indices, which are not neighboring cells on a UGRID. Use AW_MEAN instead. AW_MEAN_CNTR is not an interpolation method for PointStat or GridStat and is rejected for UGRIDs (see :ref:`ugrid_interpolation`).
