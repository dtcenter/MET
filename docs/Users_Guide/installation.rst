.. _installation:

************
Installation
************

Introduction
============

This section is meant to provide guidance on installing MET. It assumes a
beginner user to MET is compiling MET from scratch and will step through
the installation process, including listing dependent libraries and how
to install them. Installation will require an understanding of the
environment and hardware that MET is being installed on as it has options
that are dependent on compiler usage, modulefiles, etc.

There are multiple supported methods for installing MET: using a provided
compilation script, Conda, Docker instances, and Apptainer instances.
All of these methods will be described below. The recommended method is
using the provided
:ref:`compile_script_install`.

Some organizations have access to precompiled versions of MET on
shared systems, making the need for self-installation unnecessary.
Users should check the
`METplus Downloads page <https://dtcenter.org/software-tools/metplus/download>`_
for the latest coordinated release’s Existing Builds page for
existing MET installations before continuing.

.. _required_external_libraries_to_build_MET:

Required External Libraries
===========================

MET is dependent on several external libraries to function properly.
The required libraries are listed below:

* `BUFRLIB <https://emc.ncep.noaa.gov/emc/pages/infrastructure/bufrlib.php>`_
  for reading PrepBufr Observation files
* `NetCDF4 <https://www.unidata.ucar.edu/software/netcdf>`_
  in C and CXX, for intermediate and output file formats
* `HDF5 <https://support.hdfgroup.org/ftp/HDF5/releases/hdf5-1.12/hdf5-1.12.2/src/hdf5-1.12.2.tar.gz>`__
  is required to support NetCDF 4. HDF5 should be built with
  `zlib <https://www.zlib.net/>`_
* `GSL <https://www.gnu.org/software/gsl/doc/html/index.html>`_
  GNU Scientific Library Developer's Version for computing
  confidence intervals (use **GSL-1.11** for **PGI** compilers)
* `Proj <https://proj.org/en/stable/>`_ Library used to instantiate grids within MET

The following libraries are conditionally required, depending on the intended
verification use and compiler language:

* `GRIB2C <https://github.com/NOAA-EMC/NCEPLIBS-g2c>`_
  Library (with dependencies Z, PNG, AEC, JASPER), if compiling GRIB2 support.
  NCEPLIBS-g2c versions through 2.3.0 decode GRIB2 fields with CCSDS
  compression at 17 to 24 bits per value incorrectly
  (`NCEPLIBS-g2c#617 <https://github.com/NOAA-EMC/NCEPLIBS-g2c/issues/617>`_).
  The upstream fix,
  `NCEPLIBS-g2c#633 <https://github.com/NOAA-EMC/NCEPLIBS-g2c/pull/633>`_,
  is not yet in a release. Until it is, the compile_MET_all.sh script patches
  the library to correct this, but a separately installed GRIB2C library is
  not patched.
* `Python <https://docs.python.org/3/>`_ Libraries,
  if compiling support for Python embedding
* `ecKit <https://github.com/ecmwf/eckit>`_
  Library, if compiling support for unstructured grids
* `ATLAS <https://github.com/ecmwf/atlas>`_
  Library, if compiling support for unstructured grids
* `HDF4 <https://www.hdfgroup.org/download/hdf4/>`__
  library if compiling the MODIS-Regrid or lidar2nc tool
* `HDF-EOS2 <http://www.hdfeos.org/software/library.php#HDF-EOS2>`__
  library if compiling the MODIS-Regrid or lidar2nc tool
* `f2c <https://www.netlib.org/f2c/>`_
  library for interfacing between Fortran and C
  (**Not required for most compilers**)

Users can take advantage of the compilation script to download and install all of the
libraries automatically, both required and conditionally required
:ref:`compile_script_install`.

.. _suggested_external_utilities:

Suggested External Utilities
============================

The following utilities have been used with success by other METplus users in their verification processes.
They are not required for MET to function, but depending on the user’s intended verification needs, they may be of use:

* `copygb utility <https://www.cpc.ncep.noaa.gov/products/wesley/copygb.html>`_
  for re-gridding GRIB version 1 data
* `wgrib2 utility <https://www.cpc.ncep.noaa.gov/products/wesley/wgrib2/>`_
  for re-gridding GRIB version 2 data
* `Integrated Data Viewer (IDV) <https://www.unidata.ucar.edu/software/idv>`_
  for displaying gridded data, including GRIB and NetCDF
* `ncview utility <https://anaconda.org/channels/conda-forge/packages/ncview/overview>`_
  for viewing gridded NetCDF data (e.g., the output of pcp_combine)

.. _compile_script_install:

Using the compile_MET_all.sh script
===================================

The **compile_MET_all.sh** script is designed to install MET and,
if desired, all
of the external library dependencies required for running the system on various
platforms. There are some required environment variables that need to be set
before running the script and some optional environment variables, both of
which are described below. The script relies on a bundle of tar files, which
contains all of the required and optional library packages for MET but not
MET itself. A separate command will be used to pull down the latest version of
MET in **.tar.gz** format from GitHub, which the script will then install.

The library versions that MET requires change from one release to the next, so
a separate bundle is provided for each MET version. Use the bundle that matches
the version of MET being installed:

* For an official MET release or a release candidate (rcN), download
  **tar_files.met-vX.Y.tgz**, where X.Y is the major and minor version of MET
  (e.g., **tar_files.met-v13.0.tgz** for MET 13.0.0, its release candidates,
  and its bugfix releases).
* For a beta version of MET (betaN) or the *develop* branch, download `tar_files.met-base-develop.tgz <https://dtcenter.ucar.edu/dfiles/code/METplus/MET/installation/tar_files.met-base-develop.tgz>`_,
  which contains the libraries the development version requires.

Do not use the unversioned **tar_files.tgz** bundle. It is not updated for
each release and may contain library versions that are not compatible with
this version of MET.

To begin, create and change to a directory where the latest version of MET will be
installed. Assuming that the following guidance uses “/d1” as the parent directory,
a suggested format is a path to a “met” directory, followed by the version number
subdirectory (e.g., /d1/met/13.0.0).
Next, download the
`compile_MET_all.sh <https://raw.githubusercontent.com/dtcenter/MET/HEAD/internal/scripts/installation/compile_MET_all.sh>`_
script and
`tar_files.met-base-develop.tgz <https://dtcenter.ucar.edu/dfiles/code/METplus/MET/installation/tar_files.met-base-develop.tgz>`_
file and place both of these files in the
new directory. These files are available either
through using the hyperlinks provided or by entering the following commands in
the terminal while in the directory MET will be installed in:

.. code-block:: ini

  wget https://raw.githubusercontent.com/dtcenter/MET/HEAD/internal/scripts/installation/compile_MET_all.sh
  wget https://dtcenter.ucar.edu/dfiles/code/METplus/MET/installation/tar_files.met-base-develop.tgz

The tar files will need to be extracted in the MET installation directory:

.. code-block:: ini

  tar -zxf tar_files.met-base-develop.tgz

To make the compilation script into an executable, change the permissions to the following:

.. code-block:: ini

  chmod 775 compile_MET_all.sh

Now change directories to the one that was created from expanding the tar files:

.. code-block:: ini

  cd tar_files

The next step will be to identify and download the latest MET release as a
tar file (e.g., v13.0.0.tar.gz) and place it in
the *tar_files* directory. The file is available from the
MET line under the “RECOMMENDED - COMPONENTS” section on the
`METplus website <https://dtcenter.org/software-tools/metplus/download>`_ or
by using a wget command while in the *tar_files* directory:

.. code-block:: ini

  wget https://github.com/dtcenter/MET/archive/refs/tags/v13.0.0.tar.gz

.. _Install_Required-libraries-and:

Environment Variables to Run Script
-----------------------------------

Before running the compilation script, there are five environment variables
that are required:
**TEST_BASE**, **COMPILER**, **MET_SUBDIR**, **MET_TARBALL**, and **USE_MODULES**.

If compiling support for Python embedding, the script will need the following
additional environment variables: **MET_PYTHON**, **MET_PYTHON_CC**, and
**MET_PYTHON_LD**.

All of these environment variables are discussed in further detail in the
Environment Variable Descriptions section below. An easy way to set these
environment variables is in an environment configuration file
(for example, **install_met_env.<machine_name>**). An example environment
configuration file to start with (**install_met_env.generic_gnu**),
as well as the environment configuration files used on HPCs at NCAR and NOAA,
can be found in the `MET GitHub repository <https://github.com/dtcenter/MET>`_ in the
`scripts/installation/config <https://github.com/dtcenter/MET/tree/HEAD/internal/scripts/installation/config>`_
directory.

.. note:: Starting with MET-12.0.0, C++17 is the default C++ standard for MET due to the requirements of its dependent libraries. However, MET itself only makes use of C++11 features.

  The ATLAS library (conditionally required for MET, if support for
  unstructured grids is desired)
  `versions 0.33.0 <https://github.com/ecmwf/atlas/releases/tag/0.33.0>`_
  and later requires compiler support for the C++17 standard.

  At this time, users with systems that do not yet support the C++17
  standard, can still compile MET with an older C++ standard, using an
  older version of ATLAS, by adding the MET_CXX_STANDARD variable to
  the environment configuration file as described in the **OPTIONAL**
  section below.

Environment Variable Descriptions
---------------------------------

.. dropdown:: REQUIRED

  **TEST_BASE** – Format is */d1/met/13.0.0*. This is the MET
  installation directory that was created
  at the beginning of :numref:`compile_script_install` and contains the
  **compile_MET_all.sh** script, **tar_files.met-base-develop.tgz**,
  and the *tar_files* directory from the untar command.

  **COMPILER** – Format is *compiler_version* (e.g., gnu_8.3.0). For the GNU family of compilers,
  use “gnu”; for the Intel family of compilers, use “intel”, "intel-classic",
  “intel-oneapi”, “ics”, “ips”, or “PrgEnv-intel”,
  depending on the system. If using an Intel compiler, users that have also
  set the **USE_MODULES** environment variable to TRUE should review the additional
  information below for proper configuration file setup. In the past, support was
  provided for the PGI family of compilers through “pgi”. However, this compiler
  option is no longer actively tested.

  **MET_SUBDIR** – Format is */d1/met/13.0.0*. This is the location where the top-level MET
  subdirectory will
  be installed and is often set equivalent to **TEST_BASE** (e.g., ${TEST_BASE}).

  **MET_TARBALL** – Format is *v13.0.0.tar.gz*. This is the name of the downloaded MET tarball.

  **USE_MODULES** – Format is *TRUE* or *FALSE*. Set to FALSE if using a machine that does not use
  modulefiles; set to TRUE if using a machine that does use modulefiles. For more information on
  modulefiles, visit the `Wikipedia page <https://en.wikipedia.org/wiki/Environment_Modules_(software)>`_.
  If the **USE_MODULES** setting is set to true and the compiler is an Intel compiler, please
  review the additional information below for proper configuration file setup.

  **PYTHON_MODULE** -  Format is *PythonModuleName_version* (e.g., python_3.10.4). This environment variable
  is only required if **USE_MODULES** = TRUE. To set properly, list the Python module to load
  followed by an underscore and version number. For example, setting
  **PYTHON_MODULE** =python_3.10.4
  will cause the script to run "module load python/3.10.4".

.. dropdown:: ADDITIONAL SETTINGS FOR INTEL COMPILER USERS WITH THE USE_MODULES SETTING

  It is necessary for the user to specify (in the install_met_env.<machine> config file) the
  following environment variables if using the Intel compilers:

  | For non-oneAPI Intel compilers:
  |
  | export FC=ifort
  | export F77=ifort
  | export F90=ifort
  | export CC=icc
  | export CXX=icpc


  | For oneAPI Intel compilers:
  |
  | export FC=ifx
  | export F77=ifx
  | export F90=ifx
  | export CC=icx
  | export CXX=icpx

  This is due to the machines allowing users to load a module but not setting these environment
  variables as expected, leading to failed installations. For user convenience, additional
  generic configuration files have been created that include these settings. Users with a
  classic Intel compiler are encouraged to use the install_met_env.generic_intel_classic
  configuration file, and users with a oneAPI Intel compiler should use the
  install_met_env.generic_intel_oneapi configuration file.

.. dropdown:: REQUIRED, IF COMPILING PYTHON EMBEDDING

  **MET_PYTHON** – Format is */usr/local/python3*.
  This is the location
  containing the bin, include, lib, and share directories for Python.

  **MET_PYTHON_CC** - Format is -I followed by the directory containing
  the Python include files (e.g., -I/usr/local/python3/include/python3.10).
  This information may be obtained by
  running :code:`python3-config --cflags`;
  however, this command can, on certain systems,
  provide too much information.

  **MET_PYTHON_LD** - Format is -L followed by the directory containing
  the Python library
  files then a space, then -l followed by the necessary Python
  libraries to link to
  (e.g., -L/usr/local/python3/lib/\\ -lpython3.10\\
  -lpthread\\ -ldl\\ -lutil\\ -lm).
  The backslashes are necessary in the example shown because of
  the spaces, which will be
  recognized as the end of the value unless preceded by the “\\”
  character. Alternatively,
  a user can provide the value in quotations
  (e.g., export MET_PYTHON_LD="-L/usr/local/python3/lib/
  -lpython3.10 -lpthread -ldl -lutil -lm").
  This information may be obtained by running
  :code:`python3-config --ldflags --embed`; however,
  this command can, on certain systems, provide too much information.

.. dropdown:: OPTIONAL

  **export MAKE_ARGS="-j #"** – If there is a need to install external
  libraries, or to attempt
  to speed up the MET compilation process, this environmental
  setting can be added to the
  environment configuration file. Replace the # with the number
  of cores to use
  (as an integer) or simply specify "export MAKE_ARGS=-j"
  with no integer argument to
  start as many processes in parallel as possible. Note that Docker
  has trouble compiling
  without a specified value of cores to use.  The automated MET
  testing scripts in the
  Docker environment have been successful with a value of
  5 (e.g., export MAKE_ARGS=”-j 5”).

  **export MET_CXX_STANDARD** - Specify the version of the supported
  C++ standard. Values may be 11, 14, or 17. The default value is 17.
  (e.g., export MET_CXX_STANDARD=11)

  **export MET_LIB_C_STANDARD** - Specify the version of the C standard used to
  compile the external libraries, in the GNU dialect (e.g., export
  MET_LIB_C_STANDARD=17 compiles them with :code:`-std=gnu17`). Several of the
  external libraries predate the C23 standard that GCC 15 and later select
  by default, and they do not compile in that mode. When this variable is
  unset, the script asks the C compiler which standard it uses by default
  and falls back to 17 whenever that default is newer than C17. Set this
  variable to request a different standard, or set it to "none" to compile
  the external libraries with whatever the compiler selects by default.
  Unlike **MET_CXX_STANDARD**, which applies to the compilation of MET
  itself, this variable applies only to the external libraries. MET contains
  no C source code of its own.

  **export USE_CMAKE** - Format is *TRUE* or *FALSE*. The script builds MET
  itself with CMake, which requires CMake 3.20 or later, unless this is set
  to FALSE. The CMake build takes place in a *build_cmake* subdirectory of
  the MET source directory and writes its output to the
  *cmake.configure.log*, *met.cmake_build.log*, *met.cmake_install.log*,
  and *met.make_test.log* files. See :numref:`install_cmake` for details.
  Set **USE_CMAKE** to FALSE (e.g., export USE_CMAKE=FALSE) to build MET
  with configure and make instead, as earlier versions of the script did.
  The configure and make build is deprecated and will be removed in a
  future release.

  **export CMAKE_BUILD_TYPE** - Sets the CMake build type, which controls
  the optimization and debugging flags. The default value is RelWithDebInfo
  (e.g., export CMAKE_BUILD_TYPE=Release). Not used when **USE_CMAKE** is
  FALSE.


External Library Handling in compile_MET_all.sh
-----------------------------------------------

.. dropdown:: IF THE USER WANTS TO HAVE THE COMPILATION SCRIPT COMPILE THE LIBRARY DEPENDENCIES

  The **compile_MET_all.sh** script will compile and install MET and its
  :ref:`required_external_libraries_to_build_MET`, if needed.
  Note that if these libraries are already installed somewhere on the system,
  MET will call and use the libraries that were installed by the script.

.. dropdown:: IF THE USER ALREADY HAS THE LIBRARY DEPENDENCIES INSTALLED

  If the required external library dependencies have already been installed and don’t
  need to be reinstalled, or if compiling MET on a machine that uses modulefiles and
  the user would like to make use of the existing dependent libraries on that machine,
  there are more environment variables that need to be set to let MET know where those
  library and header files are. The following environment variables need to be added
  to the environment configuration file:

  +-------------------+--------------------------------+------------------------------+
  | **Feature**       | **Configuration Option**       | **Environment Variables**    |
  +===================+================================+==============================+
  | *Always*          |                                | MET_BUFRLIB,                 |
  |                   |                                |                              |
  | *Required*        |                                | BUFRLIB_NAME,                |
  |                   |                                |                              |
  |                   |                                | MET_PROJ,                    |
  |                   |                                |                              |
  |                   |                                | MET_HDF5,                    |
  |                   |                                |                              |
  |                   |                                | MET_NETCDF,                  |
  |                   |                                |                              |
  |                   |                                | MET_GSL                      |
  +-------------------+--------------------------------+------------------------------+
  | *Optional*        | :code:`--enable-all` or        | MET_GRIB2CLIB,               |
  |                   |                                |                              |
  | GRIB2             | :code:`--enable-grib2`         | MET_GRIB2CINC,               |
  |                   |                                |                              |
  | Support           |                                | GRIB2CLIB_NAME,              |
  |                   |                                |                              |
  |                   |                                | LIB_JASPER,                  |
  |                   |                                |                              |
  |                   |                                | LIB_PNG,                     |
  |                   |                                |                              |
  |                   |                                | LIB_AEC,                     |
  |                   |                                |                              |
  |                   |                                | LIB_Z                        |
  +-------------------+--------------------------------+------------------------------+
  | *Optional*        | :code:`--enable-all` or        | MET_PYTHON_BIN_EXE,          |
  |                   |                                |                              |
  | Python            | :code:`--enable-python`        | MET_PYTHON_CC,               |
  |                   |                                |                              |
  | Support           |                                | MET_PYTHON_LD                |
  +-------------------+--------------------------------+------------------------------+
  | *Optional*        | :code:`--enable-all` or        | MET_ATLAS,                   |
  |                   |                                |                              |
  | Unstructured Grid | :code:`--enable-ugrid`         | MET_ECKIT                    |
  |                   |                                |                              |
  | Support           |                                |                              |
  +-------------------+--------------------------------+------------------------------+
  | *Optional*        | :code:`--enable-all` or        | MET_HDF                      |
  |                   |                                |                              |
  | LIDAR2NC          | :code:`--enable-lidar2nc`      |                              |
  |                   |                                |                              |
  | Support           |                                |                              |
  +-------------------+--------------------------------+------------------------------+
  | *Optional*        | :code:`--enable-all` or        | MET_HDF,                     |
  |                   |                                |                              |
  | MODIS             | :code:`--enable-modis`         | MET_HDFEOS                   |
  |                   |                                |                              |
  | Support           |                                |                              |
  +-------------------+--------------------------------+------------------------------+
  | *Optional*        | :code:`--enable-profiler`      |                              |
  |                   |                                |                              |
  | Profiler          |                                |                              |
  |                   |                                |                              |
  | Support           |                                |                              |
  +-------------------+--------------------------------+------------------------------+

  Generally speaking, for each library there is a set of three
  environment variables that can
  describe the locations:
  **$MET_<lib>**, **$MET_<lib>INC** and **$MET_<lib>LIB**.

  The $MET_<lib> environment variable can be used if the external library is
  installed such that there is a main directory which has a subdirectory called
  *lib* containing the library files and another subdirectory called *include*
  containing the include files.

  Alternatively, the $MET_<lib>INC and $MET_<lib>LIB environment variables are used if the
  library and include files for an external library are installed in separate locations.
  In this case, both environment variables must be specified and the associated
  $MET_<lib> variable will be ignored.

Executing the compile_MET_all.sh script
---------------------------------------

With the proper files downloaded and the environment configuration file set to the
particular system’s needs, MET is ready for installation. The screenshot below shows the
contents of the installation directory followed by the tar_files subdirectory at
this step on the machine ‘hera’.

.. code-block:: ini

  /contrib/met/13.0.0$ ls
  compile_MET_all.sh  install_met_env.hera  tar_files

  /contrib/met/13.0.0$ ls tar_files
  atlas-0.30.0.tar.gz   eckit-1.28.3.tar.gz  HDF-EOS2.16v1.00.tar.Z    netcdf-cxx4-4.3.1.tar.gz
  atlas-0.44.1.tar.gz   g2clib-2.2.0.tar.gz  jasper-2.0.25.tar.gz      proj-7.1.0.tar.gz
  bufr_v12.3.0.tar.gz   gsl-1.11.tar.gz      jpegsrc.v9e.tar.gz        sqlite-autoconf-3500300.tar.gz
  ecbuild-3.5.0.tar.gz  gsl-2.7.1.tar.gz     libaec-1.1.3.tar.gz       tiff-4.6.0.tar.gz
  ecbuild-3.7.0.tar.gz  HDF4.2r3.tar.gz      libpng-1.6.37.tar.gz      zlib-1.3.1.tar.gz
  eckit-1.20.2.tar.gz   hdf5-1.14.3.tar.gz   netcdf-c-4.9.3.tar.gz

Simply enter the following into the terminal to execute the script:

.. code-block:: ini

  ./compile_MET_all.sh install_met_env.<machine_name>

The screenshot below shows the contents of the installation directory after installation:

.. code-block:: ini

  /contrib/met/13.0.0$ ls
  MET-13.0.0  bin  compile_MET_all.sh  external_libs  install_met_env.hera  share  tar_files

To confirm that MET was installed successfully, run the following command from the installation directory to check for errors in the test file:

.. code-block:: ini

  grep -i error MET-13.0.0/met.make_test.log

If no errors are returned, the installation was successful.
Due to the highly variable nature of hardware systems, users may encounter issues during
the installation process that result in MET not being installed. If this occurs, please
first recheck that the location of all the necessary data files and scripts is correct.
Next, recheck the environment variables in the environment configuration file and
ensure there are no spelling errors or improperly set variables.
After these checks are complete, run the script again.

If there are still errors, users still have options to obtain a successful
MET installation. Check the `FAQ section of the User’s Guide on topics relevant to installation <https://metplus.readthedocs.io/projects/met/en/latest/Users_Guide/appendixA.html#met-won-t-compile>`_.
Next, review previously asked questions on the installation topic in
`GitHub Discussions <https://github.com/dtcenter/METplus/discussions/categories/installation>`_.
Users are welcome to post any questions they might have that have not been asked.
Finally, consider one of the remaining installation methods for MET,
as these may prove more successful.

.. _install_cmake:

Building MET with CMake
=======================

MET is built with CMake 3.20 or later. The **compile_MET_all.sh** script
uses CMake by default, as described in :numref:`Install_Required-libraries-and`.
Building with configure and make is still supported but deprecated, and it
will be removed in a future release. Both methods build the same tools and
install them in the same layout.

To run CMake directly, the external libraries listed in
:ref:`required_external_libraries_to_build_MET` must already be installed.
Enter the following from the top of the MET source directory:

.. code-block:: ini

  cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/path/to/install -DMET_ENABLE_ALL=ON
  cmake --build build --parallel 8
  cmake --install build

CMake does not build in the source directory itself, so the build directory
(*build* above) must be different from the source directory. The tools are
installed in the *bin* subdirectory of the installation prefix and the data
and scripts in *share/met*, which is also the default value of **MET_BASE**.
Set the build type with **-DCMAKE_BUILD_TYPE**, for example RelWithDebInfo
or Release. When it is not set, MET is compiled without optimization.

To run the same tests that **compile_MET_all.sh** runs after installing,
enter the following from the top of the MET source directory, naming the
installed *bin* directory and the build directory used above. Both must be
absolute paths, because make runs the tests from the *scripts* directory:

.. code-block:: ini

  make -C scripts MET_BIN_DIR=/path/to/install/bin MET_CONFIG_H=$PWD/build/include/config.h

CMake finds the external libraries using the same environment variables as
configure: **MET_<lib>**, **MET_<lib>INC**, and **MET_<lib>LIB** for each
library, **BUFRLIB_NAME** and **GRIB2CLIB_NAME** for the BUFR and GRIB2C
library names, and **MET_PYTHON_BIN_EXE** for Python. Each of these may
also be given as a CMake variable, for example
**-DMET_NETCDF=/path/to/netcdf**. CMake also searches the directories named
by **LIB_JASPER**, **LIB_LIBPNG**, **LIB_LIBAEC**, and **LIB_Z** and by the
**-L** options in **LDFLAGS**, which is where the jasper and PNG libraries
needed for GRIB2 support are usually found. Note these differences from
configure:

* **BUFRLIB_NAME** and **GRIB2CLIB_NAME** each name a single library, such
  as *-lbufr_4* or *bufr_4*. When they are not set, CMake looks for
  *bufr* or *bufr_4*, and for *g2c* or *grib2c*.
* **MET_PYTHON_CC** and **MET_PYTHON_LD** are not used. CMake finds the
  Python compiler and linker flags from the interpreter named by
  **MET_PYTHON_BIN_EXE**.
* **CFLAGS**, **CXXFLAGS**, and **LDFLAGS** are read only the first time
  CMake configures a build directory. To change them, remove the build
  directory and run CMake again.

The configure options correspond to the following CMake options, each set
with **-D<option>=ON** or **-D<option>=OFF**:

.. list-table::
  :header-rows: 1

  * - configure option
    - CMake option
  * - :code:`--enable-all`
    - MET_ENABLE_ALL
  * - :code:`--enable-grib2`
    - MET_ENABLE_GRIB2
  * - :code:`--enable-python`
    - MET_ENABLE_PYTHON
  * - :code:`--enable-ugrid`
    - MET_ENABLE_UGRID
  * - :code:`--enable-lidar2nc`
    - MET_ENABLE_LIDAR2NC
  * - :code:`--enable-modis`
    - MET_ENABLE_MODIS
  * - :code:`--enable-profiler`
    - MET_ENABLE_PROFILER
  * - :code:`--disable-openmp`
    - MET_ENABLE_OPENMP=OFF
  * - :code:`--disable-block4`
    - MET_ENABLE_BLOCK4=OFF
  * - :code:`--enable-static_linking`
    - MET_ENABLE_STATIC_LINKING
  * - :code:`--disable-<tool>`, for example :code:`--disable-mode`
    - MET_ENABLE_<TOOL>=OFF, for example MET_ENABLE_MODE=OFF

As with configure, **MET_ENABLE_ALL** turns on every optional feature except
the profiler. The C++ standard is set by the **MET_CXX_STANDARD**
environment variable or the CMake variable of the same name, and defaults
to 17.

.. _conda_install:

Using Conda for Installing MET
==============================

The MET executables are available from the
`conda-forge <https://conda-forge.org/>`_ channel for installation using
Conda or Mamba. MET is not distributed as a package of its own. It is
included in the **metplus** package, which installs the MET executables
along with the METplus wrappers. The package is built for Linux and macOS.
It is not available for Windows.

The version of MET in the **metplus** package is the version paired with
that METplus release, so it may not be the latest MET release. Check the
`METplus package overview on Anaconda.org <https://anaconda.org/channels/conda-forge/packages/metplus/overview>`_
for the versions that are available and the supported Python versions.

Create a new Conda environment (optional):

.. code-block:: bash

  conda create --name metplus_env python=3.12

Activate the new environment or an existing one:

.. code-block:: bash

  conda activate metplus_env

Install the **metplus** package from the **conda-forge** channel:

.. code-block:: bash

  conda install -c conda-forge metplus

Activating the environment places the MET executables on the
:code:`PATH` and sets the **MET_BASE** environment variable, so the MET
tools can be run directly:

.. code-block:: bash

  plot_data_plane -version

MET is compiled with Python embedding enabled, using the Python installed
in the environment. Install any packages needed by Python embedding scripts
into the same environment.

See the
`Conda section of the METplus Wrappers User's Guide <https://metplus.readthedocs.io/en/latest/Users_Guide/getting_started.html#metplus-conda>`_
for more information.

Using Docker for Running MET
============================

Docker is a system that seeks to eliminate some of the complexities associated with
downloading various software and any library dependencies it might have by allowing
users to run inside a preset container. Instead of using a hard copy of an application,
Docker allows users to pull images of the application and run those within the
Docker environment. This is beneficial to both developers (who no longer have to
design with every possible system environment in mind) and users (who can skip tracking
down system environment settings and meet with success faster) alike.

MET has numerous version images for Docker users and continues to be released as
images at the same interval as system releases. While the advantages of Docker can
make it an appealing installation route for first-time users, it does require
privileged user access that will result in an unsuccessful installation if not
available. Please ensure the user has high system access
(e.g., admin access) before attempting this method.

Installing Docker
-----------------

To begin, download and install the correct version of Docker for the
intended system.
`The Docker installation webpage <https://www.docker.com/>`_
should detect what
system is accessing the webpage and auto select the appropriate
version. If a different version is required, select the correct
version from the dropdown option. Follow Docker’s instructions
for a successful installation.

Loading the Latest Docker Image of MET
--------------------------------------

Once the installation of Docker has been confirmed to be successful,
all that’s needed to run MET is to download the latest image of MET
in Docker. To accomplish that, use the pull command, with the latest
MET version number, for example:

.. code-block:: ini

  docker pull dtcenter/met:13.0.0

Omitting the
version number will result in an error due to Docker’s behavior
of attempting to retrieve an image with the “latest” tag, which
MET no longer uses.

Running the Docker version of MET
---------------------------------

All that is left to do is launch a shell in the Docker container.
This is accomplished with the command:

.. code-block:: ini

  docker run -it --rm dtcenter/met /bin/bash

Note that the "--rm" command was added to automatically remove the
container created
from the image once exiting Docker. Simply remove this command if the
container should persist after exiting. If there is an error
during this run command, try adding the latest MET version number
the same way the latest image of MET was pulled:

.. code-block:: ini

  docker run -it --rm dtcenter/met:13.0.0 /bin/bash

If the usage of MET via Docker images was successful, it is highly
recommended to move on
to using the METplus wrappers of the tools, which have their own
Docker image.
Instructions for obtaining that image are in the
`METplus Wrappers User's Guide <https://metplus.readthedocs.io/en/latest/Users_Guide/getting_started.html#metplus-in-docker>`_.

Using Apptainer for Running MET
===============================

Similar to Docker, Apptainer (formerly Singularity) removes some of the
complexities associated with downloading various library dependencies and
runs inside a preset container. Apptainer is incredibly flexible and was
designed to function on High Performance Computing (HPC) systems. It can
utilize Container Library and Docker images, meaning users can benefit
from the Docker images that already exist for MET.

Perhaps the biggest benefit of using Apptainer (aside from its agnostic
platform availability) is its nonrequirement of root permissions. This can
be one of the only ways users operating on large-scale, shared computing
resources can access MET. That, plus the relatively simple installation of
Apptainer and retrieval of Docker images, should help any users experiencing
difficulties with MET installation using previous methods achieve success.

Installing Apptainer
--------------------

To begin, download and install the correct version of Apptainer for the
intended system. The method of installing from code is outlined in
`Apptainer’s INSTALL.md file <https://github.com/apptainer/apptainer/blob/main/INSTALL.md>`_
on their GitHub page. If users require an alternate method to
install Apptainer, the
`Admin guide <https://apptainer.org/docs/admin/main/installation.html>`_
will provide further details.

Loading the Latest MET Image
----------------------------

Similar to Docker, Apptainer will build the container based off of the
MET image in a single command. To accomplish this, Apptainer’s
“Swiss army knife”  :code:`build`
command is used. Use the latest MET version number in
conjunction with :code:`build`
to make the container:

.. code-block:: ini

  singularity build met-13.0.0.sif docker://dtcenter/met:13.0.0

Running the MET Container
-------------------------

The container is now ready for usage! Simply use the :code:`exec`
command to invoke the MET container, along with the appropriate
MET command line usage:

.. code-block:: ini

  singularity exec met-13.0.0.sif plot_data_plane /home/data/fcst_006.grb2 image_output.ps ‘name=”TMP”; level=”Z0”;’

Stopping the Apptainer Instance
-------------------------------

Once work is complete within the instance, the :code:`stop`
command can be used to end the instance. This command will need to
be used otherwise the instance will continue to run in the background:

.. code-block:: ini

  singularity instance stop /path/to/container/met-13.0.0.sif met-13.0.0

Now that MET is successfully installed, it is highly recommended to
next install the METplus wrappers to take full advantage of
`Python integration <https://metplus.readthedocs.io/en/latest/Users_Guide/installation.html>`_.
Users can also proceed to the
`Tutorial <https://dtcenter.org/software-tools/metplus/online-tutorial>`_
and run through the examples that only utilize the MET processes
(METplus wrapper applications and commands will not work unless
METplus wrappers are also installed).
