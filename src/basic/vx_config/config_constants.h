// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*
// ** Copyright UCAR (c) 1992 - 2026
// ** University Corporation for Atmospheric Research (UCAR)
// ** National Center for Atmospheric Research (NCAR)
// ** Research Applications Lab (RAL)
// ** P.O.Box 3000, Boulder, Colorado, 80307-3000, USA
// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*
////////////////////////////////////////////////////////////////////////

#ifndef __CONFIG_CONSTANTS_H__
#define __CONFIG_CONSTANTS_H__

#include "vx_util.h"

#include "GridTemplate.h"
#include "int_array.h"
#include "gsl_randist.h"
#include "config_gaussian.h"
#include "config_funcs.h"
#include "field_type.h"
#include "interp_mthd.h"

////////////////////////////////////////////////////////////////////////

//
// Enumeration for output_flag configuration parameter
//

enum class STATOutputType {
   None, // Do not output this line type
   Stat, // Write output to the .stat file
   Both  // Write output to .stat and .txt files
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for set logic
//

enum class SetLogic {
   None,         // Default
   Union,        // Union
   Intersection, // Intersection
   SymDiff       // Symmetric Difference
};

////////////////////////////////////////////////////////////////////////

//
// Corresponding SetLogic strings
//

static const char setlogic_abbr_union[]          = "or";
static const char setlogic_abbr_intersection[]   = "and";
static const char setlogic_abbr_symdiff[]        = "symdiff";

static const char setlogic_symbol_union[]        = "||";
static const char setlogic_symbol_intersection[] = "&&";
static const char setlogic_symbol_symdiff[]      = "*";

////////////////////////////////////////////////////////////////////////

//
// Enumeration for track type configuration parameters
//

enum class TrackType {
   None,  // Default
   ADeck, // Apply to ADeck tracks
   BDeck, // Apply to BDeck tracks
   Both   // Apply to both ADeck and BDeck tracks
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for tropical cyclone diagnostic types
//

enum class DiagType {
   None,      // Default
   CIRA_RT,   // Realtime CIRA Tropical Cyclone Diagnostics
   CIRA_Dev,  // Developmental CIRA Tropical Cyclone Diagnostics
   SHIPS_RT,  // Realtime SHIPS Large Scale Diagnostics
   SHIPS_Dev  // Developmental SHIPS Large Scale Diagnostics
};

////////////////////////////////////////////////////////////////////////

//
// Corresponding diagnostic type strings
//

static const char cira_diag_str[]      = "CIRA_DIAG";
static const char cira_diag_rt_str[]   = "CIRA_DIAG_RT";
static const char cira_diag_dev_str[]  = "CIRA_DIAG_DEV";
static const char ships_diag_str[]     = "SHIPS_DIAG";
static const char ships_diag_rt_str[]  = "SHIPS_DIAG_RT";
static const char ships_diag_dev_str[] = "SHIPS_DIAG_DEV";

////////////////////////////////////////////////////////////////////////

//
// Enumeration for 12-hour interpolation logic
//

enum class Interp12Type {
   None,   // Do not apply 12-hour interpolation logic
   Fill,   // Fill in missing 'I' tracks with '2' tracks
   Replace // Replace all 'I' tracks with '2' tracks
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for all the possible STAT line types
//

enum class STATLineType {

   sl1l2,
   sal1l2,
   vl1l2,
   val1l2,

   vcnt,

   fho,
   ctc,
   cts,
   mctc,
   mcts,
   cnt,
   pct,
   pstd,
   pjc,
   prc,
   mpr,
   seeps,
   seeps_mpr,
   nbrctc,
   nbrcts,
   nbrcnt,
   isc,
   wdir,
   ecnt,
   rps,
   rhist,
   phist,
   orank,
   ssvar,
   relp,
   eclv,
   grad,
   dmap,
   genmpr,
   ssidx,
   header,

   none

};

////////////////////////////////////////////////////////////////////////

//
// Corresponding line type strings
//

static const char stat_sl1l2_str[]     = "SL1L2";
static const char stat_sal1l2_str[]    = "SAL1L2";
static const char stat_vl1l2_str[]     = "VL1L2";
static const char stat_val1l2_str[]    = "VAL1L2";
static const char stat_vcnt_str[]      = "VCNT";
static const char stat_fho_str[]       = "FHO";
static const char stat_ctc_str[]       = "CTC";
static const char stat_cts_str[]       = "CTS";
static const char stat_mctc_str[]      = "MCTC";
static const char stat_mcts_str[]      = "MCTS";
static const char stat_cnt_str[]       = "CNT";
static const char stat_pct_str[]       = "PCT";
static const char stat_pstd_str[]      = "PSTD";
static const char stat_pjc_str[]       = "PJC";
static const char stat_prc_str[]       = "PRC";
static const char stat_eclv_str[]      = "ECLV";
static const char stat_mpr_str[]       = "MPR";
static const char stat_seeps_str[]     = "SEEPS";
static const char stat_seeps_mpr_str[] = "SEEPS_MPR";
static const char stat_nbrctc_str[]    = "NBRCTC";
static const char stat_nbrcts_str[]    = "NBRCTS";
static const char stat_nbrcnt_str[]    = "NBRCNT";
static const char stat_grad_str[]      = "GRAD";
static const char stat_dmap_str[]      = "DMAP";
static const char stat_isc_str[]       = "ISC";
static const char stat_wdir_str[]      = "WDIR";
static const char stat_ecnt_str[]      = "ECNT";
static const char stat_rps_str[]       = "RPS";
static const char stat_rhist_str[]     = "RHIST";
static const char stat_phist_str[]     = "PHIST";
static const char stat_orank_str[]     = "ORANK";
static const char stat_ssvar_str[]     = "SSVAR";
static const char stat_relp_str[]      = "RELP";
static const char stat_genmpr_str[]    = "GENMPR";
static const char stat_ssidx_str[]     = "SSIDX";
static const char stat_header_str[]    = "LINE_TYPE";
static const char stat_na_str[]        = "NA";

////////////////////////////////////////////////////////////////////////

//
// Struct to store time summary information for ascii2nc
//

struct TimeSummaryInfo {
  bool        flag;        // Flag indicating whether to perform the
                           //   time summary
  bool        raw_data;    // Flag indicating whether to save the raw data
  int         beg;         // Time (specified as "HHMMSS" in config file) to
                           //   start summaries for each day of data
                           //         timestring_to_sec()
  int         end;         // Time (specified as "HHMMSS" in config file) to
                           //   end summaries for each day of data.
  int         step;        // Number of seconds between summaries
  int         width_beg;   // Offset to the beginning of the summary
                           //   time window in seconds
  int         width_end;   // Offset to the end of the summary
                           //   time_window in seconds
  int         width;       // width_end minus width_beg
  IntArray    grib_code;   // List of grib codes to do summaries for
  StringArray obs_var;     // List of obs variable for time summaries
  StringArray type;        // List of types of summaries to perform
                           //   Valid summaries are "min", "max", "range",
                           //   "mean", "stdev", "median" and "p##".
  double      vld_thresh;  // Valid data time window threshold
  int         vld_freq;    // Expected observation frequency in seconds
                           //   used to compute the ratio of valid data.

  TimeSummaryInfo() { clear(); }
  ~TimeSummaryInfo() { clear(); }
  TimeSummaryInfo(TimeSummaryInfo const &i) { *this = i; }
  TimeSummaryInfo &operator=(const TimeSummaryInfo &a) noexcept;   // SonarQube findings
  void clear();
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for bootstrapping interval configuration parameter
//

enum class BootIntervalType {
   None,  // Default
   BCA,   // Bias-Corrected and adjusted method
   PCTile // Percentile method
};

////////////////////////////////////////////////////////////////////////

//
// Struct to store bootstrapping information
//

struct BootInfo {
   BootIntervalType interval; // Bootstrap interval type
   double           rep_prop; // Proportion of sample for replicates
   int              n_rep;    // Number of replicates
   ConcatString     rng;      // GSL random number generator
   ConcatString     seed;     // RNG seed value

   BootInfo() { clear(); }
   ~BootInfo() { clear(); }
   BootInfo(const BootInfo &);
   BootInfo(BootInfo &&) noexcept;
   BootInfo &operator=(const BootInfo &);
   BootInfo &operator=(BootInfo &&) noexcept;
   void clear();
};

////////////////////////////////////////////////////////////////////////

//
// Struct to store interpolation information
//

//
// Use of the interpolation methods for the unstructured grid
//

enum class UGridInterpUse {
   Point,     // Interpolation to the point observations (Point-Stat)
   Smoothing, // Smoothing of the gridded fields (Grid-Stat)
   Regrid     // Regridding from the unstructured grid
};

struct InterpInfo {
   FieldType   field;      // How to apply interpolation options
   double      vld_thresh; // Valid data interpolation threshold
   int         n_interp;   // Number of interpolation types
   StringArray method;     // Interpolation methods
   IntArray    width;      // Interpolation widths
   GaussianInfo gaussian;  // Gaussian smoothing
   GridTemplateFactory::GridTemplates shape; // Interpolation shape

   InterpInfo() { clear(); }
   ~InterpInfo() { clear(); }
   InterpInfo(InterpInfo const &i) { *this = i; }
   InterpInfo &operator=(const InterpInfo &a) noexcept; // SonarQube findings
   void clear();
   void validate(); // Ensure that width and method are accordant

   // Exit for methods not supported on an unstructured grid
   void validate_ugrid(UGridInterpUse use, const char *caller) const;

   friend bool operator==(const InterpInfo &lhs, const InterpInfo &rhs) {
      return(lhs.field      == rhs.field      &&
             lhs.vld_thresh == rhs.vld_thresh &&
             lhs.n_interp   == rhs.n_interp   &&
             lhs.method     == rhs.method     &&
             lhs.width      == rhs.width      &&
             lhs.shape      == rhs.shape);
   }
};

////////////////////////////////////////////////////////////////////////

//
// Struct to store regridding information
//

struct RegridInfo {
   bool         enable;     // Enable or disable regridding
   FieldType    field;      // Forecast grid, observation grid, or none
   double       vld_thresh; // Valid data interpolation threshold
   ConcatString name;       // Named grid, path to gridded data file,
                            // or explicit grid definition.
   InterpMthd   method;     // Regridding method
   int          width;      // Regridding width
   GaussianInfo gaussian;   // Gaussian smoothing
   GridTemplateFactory::GridTemplates shape; // Interpolation shape

   // Process the regridded data
   UserFunc_1Arg convert_fx;    // Conversion function
   ThreshArray   censor_thresh; // Censoring thesholds
   NumArray      censor_val;    // and replacement values

   void * hook;            // not allocated

   RegridInfo() { clear(); }
   ~RegridInfo() { clear(); }
   RegridInfo(RegridInfo const &i) { *this = i; }
   RegridInfo &operator=(const RegridInfo &a) noexcept; // SonarQube findings
   void clear();
   void validate();        // ensure that width and method are accordant
   void validate_point();  // ensure that width and method are accordant
   ConcatString get_str() const;
};

////////////////////////////////////////////////////////////////////////

//
// Struct to store Climatological CDF Info
//

struct ClimoCDFInfo {
   bool        flag;        // Flag to turn on/off climo CDF logic
   int         n_bin;       // Number of climo CDF cdf bins
   ThreshArray cdf_ta;      // Array of CDF thresholds
   bool        write_bins;  // Flag for writing the individual bins
   bool        direct_prob; // Flag for the direct computation of probs

   ClimoCDFInfo() { clear(); }
   ~ClimoCDFInfo() { clear(); }
   ClimoCDFInfo(const ClimoCDFInfo &);
   ClimoCDFInfo(ClimoCDFInfo &&) noexcept;
   ClimoCDFInfo &operator=(const ClimoCDFInfo &);
   ClimoCDFInfo &operator=(ClimoCDFInfo &&) noexcept;
   void clear();
   void set_cdf_ta(int, bool &); // Construct equally-likely thresholds
};

////////////////////////////////////////////////////////////////////////

//
// Struct to store neighborhood information
//

struct NbrhdInfo {
   FieldType   field;      // Forecast grid, observation grid, or none
   double      vld_thresh; // Valid data neighborhood threshold
   IntArray    width;      // Neighborhood widths
   ThreshArray cov_ta;     // Fractional coverage thresholds
   GridTemplateFactory::GridTemplates shape; // Neighborhood shape

   NbrhdInfo() { clear(); }
   ~NbrhdInfo() { clear(); }
   NbrhdInfo(NbrhdInfo const &i) { *this = i; }
   NbrhdInfo &operator=(const NbrhdInfo &a) noexcept;  // SonarQube findings
   void clear();
};

////////////////////////////////////////////////////////////////////////

//
// Struct to store ensemble agreement scale neighborhood information
//

struct EASProbInfo {
   IntArray     width;      // Neighborhood widths
   double       vld_thresh; // Valid data neighborhood threshold
   double       alpha;      // Similarity criteria threshold
   GaussianInfo gaussian;   // Gaussian smoothing
   GridTemplateFactory::GridTemplates shape; // Neighborhood shape

   EASProbInfo() { clear(); }
   ~EASProbInfo() { clear(); }
   EASProbInfo(EASProbInfo const &i) { *this = i; }
   EASProbInfo &operator=(const EASProbInfo &a) noexcept;  // SonarQube findings
   void clear();
};

////////////////////////////////////////////////////////////////////////

//
// Struct to store HiRA information
//

struct HiRAInfo {
   bool        flag;        // Flag to turn on/off HiRA logic
   IntArray    width;       // Array for HiRA widths
   double      vld_thresh;  // Proportion of valid data values
   ThreshArray cov_ta;      // HiRA coverage (probability) thresholds
   ThreshArray prob_cat_ta; // Categorical thresholds defining probabilities
   GridTemplateFactory::GridTemplates shape; // Area shape

   HiRAInfo() { clear(); }
   ~HiRAInfo() { clear(); }
   HiRAInfo(HiRAInfo const &i) { *this = i; }
   HiRAInfo &operator=(const HiRAInfo &a) noexcept; // SonarQube findings
   void clear();
};

////////////////////////////////////////////////////////////////////////

//
// Struct to store plotting information
//

struct PlotInfo {
   bool         flag;             // Enable options
   ConcatString color_table;      // Color table file
   double       plot_min;         // Minimum plot value
   double       plot_max;         // Maximum plot value
   bool         colorbar_flag;    // Turn on/off plotting the colorbar

   PlotInfo() { clear(); }
   ~PlotInfo() { clear(); }
   PlotInfo(PlotInfo const &i) { *this = i; }
   PlotInfo &operator=(const PlotInfo &a) noexcept;
   void clear();
};

////////////////////////////////////////////////////////////////////////

//
// Struct to store masking lat/lon point information
//

struct MaskLatLon {
   ConcatString name;       // Mask name
   SingleThresh lat_thresh; // Threshold for latitudes
   SingleThresh lon_thresh; // Threshold for longitudes

   MaskLatLon() { clear(); }
   ~MaskLatLon() { clear(); }
   MaskLatLon(const MaskLatLon &);
   MaskLatLon(MaskLatLon &&) noexcept;
   MaskLatLon &operator=(const MaskLatLon &);
   MaskLatLon &operator=(MaskLatLon &&) noexcept;
   void clear();

   friend bool operator==(const MaskLatLon &lhs, const MaskLatLon &rhs) {
      return(lhs.name       == rhs.name       &&
             lhs.lat_thresh == rhs.lat_thresh &&
             lhs.lon_thresh == rhs.lon_thresh);
   }
};

////////////////////////////////////////////////////////////////////////

//
// Struct to store wind vector metadata
//

struct WindMetadata {
   StringArray u_wind;         // U-wind field names
   StringArray v_wind;         // V-wind field names
   StringArray wind_speed;     // Wind speed field names
   StringArray wind_direction; // Wind direction field names

   WindMetadata() { clear(); }
   ~WindMetadata() { clear(); }
   WindMetadata(WindMetadata const &i) { *this = i; }
   WindMetadata &operator=(const WindMetadata &a) noexcept;
   void clear();

   bool is_u_wind(const std::string &s) const { return u_wind.has(s); }
   bool is_v_wind(const std::string &s) const { return v_wind.has(s); }
   bool is_wind_speed(const std::string &s) const { return wind_speed.has(s); }
   bool is_wind_direction(const std::string &s) const { return wind_direction.has(s); }

   // Supported derivations
   bool is_kinetic_energy(const std::string &s) const { return s == "KENG"; }

   friend bool operator==(const WindMetadata &lhs, const WindMetadata &rhs) {
      return(lhs.u_wind         == rhs.u_wind     &&
             lhs.v_wind         == rhs.v_wind     &&
             lhs.wind_speed     == rhs.wind_speed &&
             lhs.wind_direction == rhs.wind_direction);
   }
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for duplicate_flag configuration parameter
//

enum class DuplicateType {
   None,  // Apply no logic for duplicate point obs
   Unique // Filter out duplicate observation values
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for obs_summary configuration parameter
//

enum class ObsSummary {
   None,    // Keep all observations, no statistics
   Nearest, // Keep only the observation closest in time
   Min,     // Keep only smallest value
   Max,     // Keep only largest value
   UW_Mean, // Calculate un-weighted mean
   DW_Mean, // Calculate time weighted mean
   Median,  // Calculate median
   Perc     // Calculate precentile
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for grid_weight_flag configuration parameter
//

enum class GridWeightType {
   None,     // Apply no grid box weighting
   Cos_Lat,  // Apply cosine latitude weighting
   Area,     // Apply true grid box area weighting
   Area_Cntr // Apply centered true grid box area weighting
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for grid_decomp_flag configuration parameter
//

enum class GridDecompType {
   None, // Default
   Auto, // Automatic tiling
   Tile, // User-specified tile definitions
   Pad   // Pad out to next largest tile
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for wavelet.type configuration parameter
//

enum class WaveletType {
   None,        // Default
   Haar,        // Haar wavelet
   Haar_Cntr,   // Centered Haar wavelet
   Daub,        // Daubechies wavelet
   Daub_Cntr,   // Centered Daubechies wavelet
   BSpline,     // BSpline wavelet
   BSpline_Cntr // Centered BSpline wavelet
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for MODE merging options
//

enum class MergeType {
   None,   // No additional merging
   Both,   // Double-threshold and fuzzy engine
   Thresh, // Double-threshold only
   Engine  // Fuzzy engine only
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for MODE matching options
//

enum class MatchType {
   None,      // No matching
   MergeBoth, // Match with merging in both fcst and obs
   MergeFcst, // Match with merging in fcst only
   NoMerge    // Match with no additional merging
};

////////////////////////////////////////////////////////////////////////

//
// Enumeration for Grid-Diag Power Spectrum missing flag options
//

enum class MissingDataType {
   None, // No missing data type
   Mean, // Replace missing data with the mean of the field
   Value // Replace missing data with a constant value
};

//
// Struct to store power spectrum information
//

struct PowerSpectrumInfo {
   MissingDataType missing_flag;
   double          missing_value;
   double          vld_thresh;

   PowerSpectrumInfo() { clear(); }
   ~PowerSpectrumInfo() { clear(); }
   PowerSpectrumInfo(PowerSpectrumInfo const &i) { *this = i; }
   PowerSpectrumInfo &operator=(const PowerSpectrumInfo &a) noexcept;
   void clear();
};

////////////////////////////////////////////////////////////////////////
//
// Constants used in configuartion files
//
////////////////////////////////////////////////////////////////////////

static const char config_const_filename[]    = "MET_BASE/config/ConfigConstants";
static const char config_map_data_filename[] = "MET_BASE/config/ConfigMapData";

//
// Parameter key names common to multiple tools
//

static const char conf_key_exit_on_warn[]        = "exit_on_warn";
static const char conf_key_time_offset_warn[]    = "time_offset_warn";
static const char conf_key_nc_compression[]      = "nc_compression";
static const char conf_key_output_precision[]    = "output_precision";

//
// Deprecated parameter key names (MET #3455), still parsed for
// backward compatibility
//

static const char conf_key_exit_on_warn_deprecated[]     = "exit_on_warning";
static const char conf_key_time_offset_warn_deprecated[] = "time_offset_warning";
static const char conf_key_obs_err_deprecated[]          = "obs_error";

static const char conf_key_version[]           = "version";
static const char conf_key_model[]             = "model";
static const char conf_key_desc[]              = "desc";
static const char conf_key_obtype[]            = "obtype";
static const char conf_key_output_flag[]       = "output_flag";
static const char conf_key_obtype_as_group_val_flag[] = "obtype_as_group_val_flag";
static const char conf_key_obs_window[]        = "obs_window";
static const char conf_key_beg[]               = "beg";
static const char conf_key_end[]               = "end";
static const char conf_key_data[]              = "data";
static const char conf_key_fcst[]              = "fcst";
static const char conf_key_obs[]               = "obs";
static const char conf_key_quilt[]             = "quilt";
static const char conf_key_grid_res[]          = "grid_res";
static const char conf_key_data_field[]        = "data.field";
static const char conf_key_fcst_field[]        = "fcst.field";
static const char conf_key_obs_field[]         = "obs.field";
static const char conf_key_file_type[]         = "file_type";
static const char conf_key_init_time[]         = "init_time";  // YYYYMMDD[_HH[MMSS]]
static const char conf_key_valid_time[]        = "valid_time"; // YYYYMMDD[_HH[MMSS]]
static const char conf_key_lead_time[]         = "lead_time";  // HH[MMSS]
static const char conf_key_name[]              = "name";
static const char conf_key_grib_var_map[]      = "grib_var_map";
static const char conf_key_GRIB1_ptv[]         = "GRIB1_ptv";
static const char conf_key_GRIB1_center[]      = "GRIB1_center";
static const char conf_key_GRIB1_subcenter[]   = "GRIB1_subcenter";
static const char conf_key_GRIB1_rec[]         = "GRIB1_rec";
static const char conf_key_GRIB1_code[]        = "GRIB1_code";
static const char conf_key_GRIB1_tri[]         = "GRIB1_tri";

static const char conf_key_GRIB2_disc[]        = "GRIB2_disc";
static const char conf_key_GRIB2_parm_cat[]    = "GRIB2_parm_cat";
static const char conf_key_GRIB2_parm[]        = "GRIB2_parm";
static const char conf_key_GRIB2_cntr[]        = "GRIB2_cntr";
static const char conf_key_GRIB2_ltab[]        = "GRIB2_ltab";
static const char conf_key_GRIB2_mtab[]        = "GRIB2_mtab";
static const char conf_key_GRIB2_pdt[]         = "GRIB2_pdt";
static const char conf_key_GRIB2_process[]     = "GRIB2_process";
static const char conf_key_GRIB2_ens_type[]    = "GRIB2_ens_type";
static const char conf_key_GRIB2_der_type[]    = "GRIB2_der_type";
static const char conf_key_GRIB2_stat_type[]   = "GRIB2_stat_type";
static const char conf_key_GRIB2_perc_val[]    = "GRIB2_perc_val";

static const char conf_key_GRIB2_aerosol_type[]          = "GRIB2_aerosol_type";
static const char conf_key_GRIB2_aerosol_interval_type[] = "GRIB2_aerosol_interval_type";
static const char conf_key_GRIB2_aerosol_size_lower[]    = "GRIB2_aerosol_size_lower";
static const char conf_key_GRIB2_aerosol_size_upper[]    = "GRIB2_aerosol_size_upper";

static const char conf_key_GRIB2_ipdtmpl_index[] = "GRIB2_ipdtmpl_index";
static const char conf_key_GRIB2_ipdtmpl_val[]   = "GRIB2_ipdtmpl_val";
static const char conf_key_level[]             = "level";
static const char conf_key_GRIB_lvl_typ[]      = "GRIB_lvl_typ";
static const char conf_key_GRIB_lvl_val1[]     = "GRIB_lvl_val1";
static const char conf_key_GRIB_lvl_val2[]     = "GRIB_lvl_val2";
static const char conf_key_GRIB_ens[]          = "GRIB_ens";
static const char conf_key_message_type[]      = "message_type";
static const char conf_key_sid_inc[]           = "sid_inc";
static const char conf_key_sid_exc[]           = "sid_exc";
static const char conf_key_obs_qty[]           = "obs_quality";
static const char conf_key_obs_qty_inc[]       = "obs_quality_inc";
static const char conf_key_obs_qty_exc[]       = "obs_quality_exc";
static const char conf_key_convert[]           = "convert";
static const char conf_key_censor_thresh[]     = "censor_thresh";
static const char conf_key_censor_val[]        = "censor_val";
static const char conf_key_mpr_column[]        = "mpr_column";
static const char conf_key_mpr_thresh[]        = "mpr_thresh";
static const char conf_key_mpr_str_inc[]       = "mpr_str_inc";
static const char conf_key_mpr_str_exc[]       = "mpr_str_exc";
static const char conf_key_cnt_thresh[]        = "cnt_thresh";
static const char conf_key_cnt_logic[]         = "cnt_logic";
static const char conf_key_cat_thresh[]        = "cat_thresh";
static const char conf_key_prob[]              = "prob";
static const char conf_key_prob_as_scalar[]    = "prob_as_scalar"; // true/false
static const char conf_key_thresh[]            = "thresh";
static const char conf_key_thresh_lo[]         = "thresh_lo";
static const char conf_key_thresh_hi[]         = "thresh_hi";
static const char conf_key_wind_thresh[]       = "wind_thresh";
static const char conf_key_wind_logic[]        = "wind_logic";
static const char conf_key_mask_grid[]         = "mask.grid";
static const char conf_key_mask_poly[]         = "mask.poly";
static const char conf_key_mask_sid[]          = "mask.sid";
static const char conf_key_mask_llpnt[]        = "mask.llpnt";
static const char conf_key_lat_thresh[]        = "lat_thresh";
static const char conf_key_lon_thresh[]        = "lon_thresh";
static const char conf_key_lat_vname[]         = "lat_vname";
static const char conf_key_lon_vname[]         = "lon_vname";
static const char conf_key_ci_alpha[]          = "ci_alpha";
static const char conf_key_time_summary[]      = "time_summary";
static const char conf_key_flag[]              = "flag";
static const char conf_key_raw_data[]          = "raw_data";
static const char conf_key_step[]              = "step";
static const char conf_key_grib_code[]         = "grib_code";
static const char conf_key_vld_freq[]          = "vld_freq";
static const char conf_key_message_type_map[]       = "message_type_map";
static const char conf_key_message_type_group_map[] = "message_type_group_map";
static const char conf_key_obs_bufr_map[]      = "obs_bufr_map";
static const char conf_key_obs_bufr_var[]      = "obs_bufr_var";
static const char conf_key_obs_name_map[]      = "obs_name_map";
static const char conf_key_obs_prepbufr_map[]  = "obs_prepbufr_map";
static const char conf_key_key[]               = "key";
static const char conf_key_val[]               = "val";
static const char conf_key_boot_interval[]     = "boot.interval";
static const char conf_key_boot_rep_prop[]     = "boot.rep_prop";
static const char conf_key_boot_n_rep[]        = "boot.n_rep";
static const char conf_key_boot_rng[]          = "boot.rng";
static const char conf_key_boot_seed[]         = "boot.seed";
static const char conf_key_regrid[]            = "regrid";
static const char conf_key_to_grid[]           = "to_grid";
static const char conf_key_interp[]            = "interp";
static const char conf_key_field[]             = "field";
static const char conf_key_vld_thresh[]        = "vld_thresh";
static const char conf_key_type[]              = "type";
static const char conf_key_method[]            = "method";
static const char conf_key_width[]             = "width";
static const char conf_key_nbrhd[]             = "nbrhd";
static const char conf_key_cov_thresh[]        = "cov_thresh";
static const char conf_key_ps_plot_flag[]      = "ps_plot_flag";
static const char conf_key_nc_pairs_flag[]     = "nc_pairs_flag";
static const char conf_key_grid_weight_flag[]  = "grid_weight_flag";
static const char conf_key_point_weight_flag[] = "point_weight_flag";
static const char conf_key_kde_ref_angle[]     = "kde_ref_angle";
static const char conf_key_write_weights[]     = "write_weights";
static const char conf_key_duplicate_flag[]    = "duplicate_flag";
static const char conf_key_obs_summary[]       = "obs_summary";
static const char conf_key_percentile[]        = "obs_perc_value";
static const char conf_key_rank_corr_flag[]    = "rank_corr_flag";
static const char conf_key_hss_ec_value[]      = "hss_ec_value";
static const char conf_key_tmp_dir[]           = "tmp_dir";
static const char conf_key_output_prefix[]     = "output_prefix";
static const char conf_key_met_data_dir[]      = "met_data_dir";
static const char conf_key_fcst_raw_plot[]     = "fcst_raw_plot";
static const char conf_key_obs_raw_plot[]      = "obs_raw_plot";
static const char conf_key_color_table[]       = "color_table";
static const char conf_key_plot_min[]          = "plot_min";
static const char conf_key_plot_max[]          = "plot_max";
static const char conf_key_colorbar_flag[]     = "colorbar_flag";
static const char conf_key_map_data_source[]   = "map_data.source";
static const char conf_key_file_name[]         = "file_name";
static const char conf_key_line_color[]        = "line_color";
static const char conf_key_line_width[]        = "line_width";
static const char conf_key_line_dash[]         = "line_dash";
static const char conf_key_latlon_flag[]       = "latlon";
static const char conf_key_raw_flag[]          = "raw";
static const char conf_key_diff_flag[]         = "diff";
static const char conf_key_climo_flag[]        = "climo";
static const char conf_key_climo_cdp_flag[]    = "climo_cdp";
static const char conf_key_seeps_flag[]        = "seeps";
static const char conf_key_apply_mask_flag[]   = "apply_mask";
static const char conf_key_object_raw_flag[]   = "object_raw";
static const char conf_key_object_id_flag[]    = "object_id";
static const char conf_key_cluster_id_flag[]   = "cluster_id";
static const char conf_key_polylines_flag[]    = "polylines";
static const char conf_key_do_2d_att_flag[]    = "attributes_2d";
static const char conf_key_do_3d_att_flag[]    = "attributes_3d";
static const char conf_key_grib_ens_hi_res_ctl[]  = "hi_res_ctl";
static const char conf_key_grib_ens_low_res_ctl[] = "low_res_ctl";
static const char conf_key_shape[]             = "shape";
static const char conf_key_gaussian_dx[]       = "gaussian_dx";
static const char conf_key_gaussian_radius[]   = "gaussian_radius";
static const char conf_key_trunc_factor[]      = "gaussian_trunc_factor";
static const char conf_key_eclv_points[]       = "eclv_points";
static const char conf_key_var_name_map[]      = "var_name_map";
static const char conf_key_metadata_map[]      = "metadata_map";
static const char conf_key_obs_to_qc_map[]     = "obs_to_qc_map";
static const char conf_key_missing_thresh[]    = "missing_thresh";
static const char conf_key_control_id[]        = "control_id";
static const char conf_key_ens_member_ids[]    = "ens_member_ids";
static const char conf_key_seeps_grid_climo_name[]  = "seeps_grid_climo_name";
static const char conf_key_seeps_point_climo_name[] = "seeps_point_climo_name";
static const char conf_key_seeps_p1_thresh[]        = "seeps_p1_thresh";
static const char conf_key_ugrid_coordinates_file[] = "ugrid_coordinates_file";
static const char conf_key_ugrid_dataset[]          = "ugrid_dataset";
static const char conf_key_ugrid_map_config[]       = "ugrid_map_config";
static const char conf_key_ugrid_max_distance_km[]  = "ugrid_max_distance_km";
static const char conf_key_ugrid_metadata_map[]     = "ugrid_metadata_map";

//
// Entries to define wind vector metadata
//

static const char conf_key_u_wind_field_name[]         = "u_wind_field_name";
static const char conf_key_v_wind_field_name[]         = "v_wind_field_name";
static const char conf_key_wind_speed_field_name[]     = "wind_speed_field_name";
static const char conf_key_wind_direction_field_name[] = "wind_direction_field_name";

//
// Entries to override file metadata 
//

static const char conf_key_set_attr_name[]        = "set_attr_name";
static const char conf_key_set_attr_units[]       = "set_attr_units";
static const char conf_key_set_attr_level[]       = "set_attr_level";
static const char conf_key_set_attr_long_name[]   = "set_attr_long_name";
static const char conf_key_set_attr_grid[]        = "set_attr_grid";
static const char conf_key_set_attr_init[]        = "set_attr_init";
static const char conf_key_set_attr_valid[]       = "set_attr_valid";
static const char conf_key_set_attr_lead[]        = "set_attr_lead";
static const char conf_key_set_attr_accum[]       = "set_attr_accum";
static const char conf_key_is_precipitation[]     = "is_precipitation";
static const char conf_key_is_specific_humidity[] = "is_specific_humidity";
static const char conf_key_is_u_wind[]            = "is_u_wind";
static const char conf_key_is_v_wind[]            = "is_v_wind";
static const char conf_key_is_grid_relative[]     = "is_grid_relative";
static const char conf_key_is_wind_speed[]        = "is_wind_speed";
static const char conf_key_is_wind_direction[]    = "is_wind_direction";
static const char conf_key_is_kinetic_energy[]    = "is_kinetic_energy";
static const char conf_key_is_prob[]              = "is_prob";

//
// Climatology data parameter key names
//

static const char conf_key_climo_mean[]        = "climo_mean";
static const char conf_key_climo_mean_field[]  = "climo_mean.field";
static const char conf_key_climo_stdev[]       = "climo_stdev";
static const char conf_key_climo_stdev_field[] = "climo_stdev.field";

//
// Climatology distribution parameter key names
//

static const char conf_key_climo_cdf[]          = "climo_cdf";
static const char conf_key_cdf_bins[]           = "cdf_bins";
static const char conf_key_center_bins[]        = "center_bins";
static const char conf_key_write_bins[]         = "write_bins";
static const char conf_key_direct_prob[]        = "direct_prob";
static const char conf_key_time_interp_method[] = "time_interp_method";
static const char conf_key_day_interval[]       = "day_interval";
static const char conf_key_hour_interval[]      = "hour_interval";

//
// Topography parameter key names 
//

static const char conf_key_land_mask[]                      = "land_mask";
static const char conf_key_land_mask_flag[]                 = "land_mask.flag";
static const char conf_key_topo_mask[]                      = "topo_mask";
static const char conf_key_topo_mask_flag[]                 = "topo_mask.flag";
static const char conf_key_topo_mask_interp[]               = "topo_mask.interp";
static const char conf_key_topo_mask_use_obs_thresh[]       = "topo_mask.use_obs_thresh";
static const char conf_key_topo_mask_interp_fcst_thresh[]   = "topo_mask.interp_fcst_thresh";
static const char conf_key_lapse_rate_correction_apply_to[] = "lapse_rate_correction.apply_to";
static const char conf_key_lapse_rate_correction_value[]    = "lapse_rate_correction.value";
static const char conf_key_msl_agl_conversion_apply_to[]    = "msl_agl_conversion.apply_to";
static const char conf_key_msl_agl_conversion_apply_from[]  = "msl_agl_conversion.apply_from";
static const char conf_key_msl_agl_conversion_thresh[]      = "msl_agl_conversion.thresh";
static const char conf_key_msl_agl_conversion_msl_to_agl[]  = "msl_agl_conversion.msl_to_agl";

//
// Point-Stat specific parameter key names
//

static const char conf_key_hira[] = "hira";

//
// Pair-Stat specific parameter key names
//

static const char conf_key_fcst_pairs[] = "fcst.pairs";
static const char conf_key_obs_pairs[]  = "obs.pairs";

//
// Grid-Stat specific parameter key names
//

static const char conf_key_nc_pairs_var_name[]   = "nc_pairs_var_name";
static const char conf_key_nc_pairs_var_suffix[] = "nc_pairs_var_suffix";
// nc_pairs_var_str is deprecated and replaced by nc_pairs_var_suffix
static const char conf_key_nc_pairs_var_str[]    = "nc_pairs_var_str";
static const char conf_key_fourier[]             = "fourier";
static const char conf_key_wave_1d_beg[]         = "wave_1d_beg";
static const char conf_key_wave_1d_end[]         = "wave_1d_end";
static const char conf_key_gradient[]            = "gradient";
static const char conf_key_dx[]                  = "dx";
static const char conf_key_dy[]                  = "dy";
static const char conf_key_distance_map[]        = "distance_map";
static const char conf_key_baddeley_p[]          = "baddeley_p";
static const char conf_key_baddeley_max_dist[]   = "baddeley_max_dist";
static const char conf_key_fom_alpha[]           = "fom_alpha";
static const char conf_key_zhu_weight[]          = "zhu_weight";
static const char conf_key_beta_value[]          = "beta_value";

//
// Wavelet-Stat specific parameter key names
//

static const char conf_key_mask_missing_flag[] = "mask_missing_flag";
static const char conf_key_grid_decomp_flag[]  = "grid_decomp_flag";
static const char conf_key_tile_width[]        = "tile.width";
static const char conf_key_tile_location[]     = "tile.location";
static const char conf_key_x_ll[]              = "x_ll";
static const char conf_key_y_ll[]              = "y_ll";
static const char conf_key_wavelet_type[]      = "wavelet.type";
static const char conf_key_wavelet_member[]    = "wavelet.member";
static const char conf_key_wvlt_plot[]         = "wvlt_plot";

//
// Ensemble-Stat specific parameter key names
//

static const char conf_key_fcst_ens_thresh[]  = "fcst.ens_thresh";
static const char conf_key_fcst_vld_thresh[]  = "fcst.vld_thresh";
static const char conf_key_nc_var_str[]       = "nc_var_str";
static const char conf_key_nbrhd_prob[]       = "nbrhd_prob";
static const char conf_key_nmep_smooth[]      = "nmep_smooth";
static const char conf_key_eas_prob[]         = "eas_prob";
static const char conf_key_skip_const[]       = "skip_const";
static const char conf_key_rng_type[]         = "rng.type";
static const char conf_key_rng_seed[]         = "rng.seed";
static const char conf_key_nc_orank_flag[]    = "nc_orank_flag";
static const char conf_key_rank_flag[]        = "rank";
static const char conf_key_pit_flag[]         = "pit";
static const char conf_key_ssvar_bin[]        = "ens_ssvar_bin_size";
static const char conf_key_phist_bin[]        = "ens_phist_bin_size";
static const char conf_key_prob_cat_thresh[]  = "prob_cat_thresh";
static const char conf_key_prob_pct_thresh[]  = "prob_pct_thresh";
static const char conf_key_obs_err[]          = "obs_err";
static const char conf_key_dist_type[]        = "dist_type";
static const char conf_key_dist_parm[]        = "dist_parm";
static const char conf_key_inst_bias_scale[]  = "inst_bias_scale";
static const char conf_key_inst_bias_offset[] = "inst_bias_offset";

//
// Gen-Ens-Prod specific parameter key names
//

static const char conf_key_ens[]            = "ens";
static const char conf_key_ens_field[]      = "ens.field";
static const char conf_key_ens_ens_thresh[] = "ens.ens_thresh";
static const char conf_key_ens_vld_thresh[] = "ens.vld_thresh";
static const char conf_key_normalize[]      = "normalize";
static const char conf_key_ensemble_flag[]  = "ensemble_flag";
static const char conf_key_mean_flag[]      = "mean";
static const char conf_key_stdev_flag[]     = "stdev";
static const char conf_key_minus_flag[]     = "minus";
static const char conf_key_plus_flag[]      = "plus";
static const char conf_key_min_flag[]       = "min";
static const char conf_key_max_flag[]       = "max";
static const char conf_key_range_flag[]     = "range";
static const char conf_key_vld_count_flag[] = "vld_count";
static const char conf_key_frequency_flag[] = "frequency";
static const char conf_key_nep_flag[]       = "nep";
static const char conf_key_nmep_flag[]      = "nmep";
static const char conf_key_eas_flag[]       = "eas";
static const char conf_key_eas_width_flag[] = "eas_width";

// Distribution options
static const char conf_val_normal[]      = "NORMAL";
static const char conf_val_exponential[] = "EXPONENTIAL";
static const char conf_val_chisquared[]  = "CHISQUARED";
static const char conf_val_gamma[]       = "GAMMA";
static const char conf_val_uniform[]     = "UNIFORM";
static const char conf_val_beta[]        = "BETA";

//
// Grid-Diag specific parameter key names
//

static const char conf_key_hist1d_flag[]         = "histogram_1d";
static const char conf_key_hist2d_flag[]         = "histogram_2d";
static const char conf_key_info_theory_flag[]    = "info_theory";
static const char conf_key_power_spectrum_flag[] = "power_spectrum";
static const char conf_key_power_spectrum[]      = "power_spectrum";
static const char conf_key_missing_flag[]        = "missing_flag";
static const char conf_key_missing_value[]       = "missing_value";

//
// STAT-Analysis and Pair-Stat specific parameter key names
//
static const char conf_key_fcst_lead[] = "fcst_lead";
static const char conf_key_obs_lead[]  = "obs_lead";

static const char conf_key_fcst_valid_beg[]  = "fcst_valid_beg";
static const char conf_key_fcst_valid_end[]  = "fcst_valid_end";
static const char conf_key_fcst_valid_inc[]  = "fcst_valid_inc";
static const char conf_key_fcst_valid_exc[]  = "fcst_valid_exc";
static const char conf_key_fcst_valid_hour[] = "fcst_valid_hour";

static const char conf_key_obs_valid_beg[]  = "obs_valid_beg";
static const char conf_key_obs_valid_end[]  = "obs_valid_end";
static const char conf_key_obs_valid_inc[]  = "obs_valid_inc";
static const char conf_key_obs_valid_exc[]  = "obs_valid_exc";
static const char conf_key_obs_valid_hour[] = "obs_valid_hour";

static const char conf_key_fcst_init_beg[]  = "fcst_init_beg";
static const char conf_key_fcst_init_end[]  = "fcst_init_end";
static const char conf_key_fcst_init_inc[]  = "fcst_init_inc";
static const char conf_key_fcst_init_exc[]  = "fcst_init_exc";
static const char conf_key_fcst_init_hour[] = "fcst_init_hour";

static const char conf_key_obs_init_beg[]  = "obs_init_beg";
static const char conf_key_obs_init_end[]  = "obs_init_end";
static const char conf_key_obs_init_inc[]  = "obs_init_inc";
static const char conf_key_obs_init_exc[]  = "obs_init_exc";
static const char conf_key_obs_init_hour[] = "obs_init_hour";

//
// STAT-Analysis specific parameter key names
//
static const char conf_key_fcst_var[]            = "fcst_var";
static const char conf_key_obs_var[]             = "obs_var";
static const char conf_key_fcst_units[]          = "fcst_units";
static const char conf_key_obs_units[]           = "obs_units";
static const char conf_key_fcst_lev[]            = "fcst_lev";
static const char conf_key_obs_lev[]             = "obs_lev";
static const char conf_key_vx_mask[]             = "vx_mask";
static const char conf_key_interp_mthd[]         = "interp_mthd";
static const char conf_key_interp_pnts[]         = "interp_pnts";
static const char conf_key_fcst_thresh[]         = "fcst_thresh";
static const char conf_key_obs_thresh[]          = "obs_thresh";
static const char conf_key_alpha[]               = "alpha";
static const char conf_key_line_type[]           = "line_type";
static const char conf_key_column[]              = "column";
static const char conf_key_out_alpha[]           = "out_alpha";
static const char conf_key_vif_flag[]            = "vif_flag";
static const char conf_key_wmo_sqrt_stats[]      = "wmo_sqrt_stats";
static const char conf_key_wmo_fisher_stats[]    = "wmo_fisher_stats";
static const char conf_key_jobs[]                = "jobs";
static const char conf_key_ss_index_name[]       = "ss_index_name";
static const char conf_key_ss_index_vld_thresh[] = "ss_index_vld_thresh";

//
// MODE specific parameter key names
//

static const char conf_key_raw_thresh[]            = "raw_thresh";
static const char conf_key_conv_radius[]           = "conv_radius";
static const char conf_key_conv_thresh[]           = "conv_thresh";
static const char conf_key_filter_attr_name[]      = "filter_attr_name";
static const char conf_key_filter_attr_thresh[]    = "filter_attr_thresh";
static const char conf_key_area_thresh[]           = "area_thresh";
static const char conf_key_inten_perc_value[]      = "inten_perc_value";
static const char conf_key_inten_perc_thresh[]     = "inten_perc_thresh";
static const char conf_key_merge_thresh[]          = "merge_thresh";
static const char conf_key_merge_flag[]            = "merge_flag";
static const char conf_key_match_flag[]            = "match_flag";
static const char conf_key_max_centroid_dist[]     = "max_centroid_dist";
static const char conf_key_mask_grid_flag[]        = "mask.grid_flag";
static const char conf_key_mask_poly_flag[]        = "mask.poly_flag";
static const char conf_key_weight[]                = "weight";
static const char conf_key_interest_function[]     = "interest_function";
static const char conf_key_centroid_dist[]         = "centroid_dist";
static const char conf_key_boundary_dist[]         = "boundary_dist";
static const char conf_key_convex_hull_dist[]      = "convex_hull_dist";
static const char conf_key_angle_diff[]            = "angle_diff";
static const char conf_key_aspect_diff[]           = "aspect_diff";
static const char conf_key_area_ratio[]            = "area_ratio";
static const char conf_key_int_area_ratio[]        = "int_area_ratio";
static const char conf_key_curvature_ratio[]       = "curvature_ratio";
static const char conf_key_complexity_ratio[]      = "complexity_ratio";
static const char conf_key_inten_perc_ratio[]      = "inten_perc_ratio";
static const char conf_key_object_plot[]           = "object_plot";
static const char conf_key_intensity_percentile[]  = "intensity_percentile";
static const char conf_key_total_interest_thresh[] = "total_interest_thresh";
static const char conf_key_print_interest_thresh[] = "print_interest_thresh";
static const char conf_key_min_volume           [] = "min_volume";
static const char conf_key_plot_valid_flag[]       = "plot_valid_flag";
static const char conf_key_plot_gcarc_flag[]       = "plot_gcarc_flag";
static const char conf_key_ct_stats_flag[]         = "ct_stats_flag";
static const char conf_key_shift_right[]           = "shift_right";

//
// Multivar MODE specific parameter key names
//

static const char conf_key_multivar_logic          [] = "multivar_logic";
static const char conf_key_multivar_name           [] = "multivar_name";
static const char conf_key_multivar_level          [] = "multivar_level";
static const char conf_key_fcst_multivar_compare_index [] = "multivar_intensity_compare_fcst";
static const char conf_key_obs_multivar_compare_index [] = "multivar_intensity_compare_obs";

//
//  MTD specific parameter key names
//

static const char conf_key_conv_time_window    [] = "conv_time_window";
static const char conf_key_space_centroid_dist [] = "space_centroid_dist";
static const char conf_key_time_centroid_delta [] = "time_centroid_delta";
static const char conf_key_speed_delta         [] = "speed_delta";
static const char conf_key_direction_diff      [] = "direction_diff";
static const char conf_key_volume_ratio        [] = "volume_ratio";
static const char conf_key_axis_angle_diff     [] = "axis_angle_diff";
static const char conf_key_start_time_delta    [] = "start_time_delta";
static const char conf_key_end_time_delta      [] = "end_time_delta";

static const char conf_key_nc_output           [] = "nc_output";
static const char conf_key_txt_output          [] = "txt_output";
static const char conf_key_do_polylines_flag   [] = "do_polylines";

//
// PB2NC specific parameter key names
//

static const char conf_key_datetime[]              = "datetime";
static const char conf_key_station_id[]            = "station_id";
static const char conf_key_elevation_range[]       = "elevation_range";
static const char conf_key_pb_report_type[]        = "pb_report_type";
static const char conf_key_in_report_type[]        = "in_report_type";
static const char conf_key_instrument_type[]       = "instrument_type";
static const char conf_key_level_range[]           = "level_range";
static const char conf_key_level_category[]        = "level_category";
static const char conf_key_obs_grib_code[]         = "obs_grib_code";
static const char conf_key_quality_mark_thresh[]   = "quality_mark_thresh";
static const char conf_key_event_stack_flag[]      = "event_stack_flag";
static const char conf_key_use_var_id[]            = "use_var_id";

//
// MODE-Analysis specific parameter key names
//

static const char conf_key_single[]                         = "single";
static const char conf_key_pair[]                           = "pair";
static const char conf_key_simple[]                         = "simple";
static const char conf_key_cluster[]                        = "cluster";
static const char conf_key_matched[]                        = "matched";
static const char conf_key_unmatched[]                      = "unmatched";
static const char conf_key_fcst_thr[]                       = "fcst_thr";
static const char conf_key_obs_thr[]                        = "obs_thr";
static const char conf_key_fcst_accum[]                     = "fcst_accum";
static const char conf_key_obs_accum[]                      = "obs_accum";
static const char conf_key_fcst_rad[]                       = "fcst_rad";
static const char conf_key_obs_rad[]                        = "obs_rad";
static const char conf_key_area_min[]                       = "area_min";
static const char conf_key_area_max[]                       = "area_max";
static const char conf_key_area_thresh_min[]                = "area_thresh_min";
static const char conf_key_area_thresh_max[]                = "area_thresh_max";
static const char conf_key_intersection_area_min[]          = "intersection_area_min";
static const char conf_key_intersection_area_max[]          = "intersection_area_max";
static const char conf_key_union_area_min[]                 = "union_area_min";
static const char conf_key_union_area_max[]                 = "union_area_max";
static const char conf_key_symmetric_diff_min[]             = "symmetric_diff_min";
static const char conf_key_symmetric_diff_max[]             = "symmetric_diff_max";
static const char conf_key_fcst_valid_min[]                 = "fcst_valid_min";
static const char conf_key_fcst_valid_max[]                 = "fcst_valid_max";
static const char conf_key_obs_valid_min[]                  = "obs_valid_min";
static const char conf_key_obs_valid_max[]                  = "obs_valid_max";
static const char conf_key_fcst_init_min[]                  = "fcst_init_min";
static const char conf_key_fcst_init_max[]                  = "fcst_init_max";
static const char conf_key_obs_init_min[]                   = "obs_init_min";
static const char conf_key_obs_init_max[]                   = "obs_init_max";
static const char conf_key_centroid_x_min[]                 = "centroid_x_min";
static const char conf_key_centroid_x_max[]                 = "centroid_x_max";
static const char conf_key_centroid_y_min[]                 = "centroid_y_min";
static const char conf_key_centroid_y_max[]                 = "centroid_y_max";
static const char conf_key_centroid_lat_min[]               = "centroid_lat_min";
static const char conf_key_centroid_lat_max[]               = "centroid_lat_max";
static const char conf_key_centroid_lon_min[]               = "centroid_lon_min";
static const char conf_key_centroid_lon_max[]               = "centroid_lon_max";
static const char conf_key_axis_ang_min[]                   = "axis_ang_min";
static const char conf_key_axis_ang_max[]                   = "axis_ang_max";
static const char conf_key_length_min[]                     = "length_min";
static const char conf_key_length_max[]                     = "length_max";
static const char conf_key_width_min[]                      = "width_min";
static const char conf_key_width_max[]                      = "width_max";
static const char conf_key_aspect_ratio_min[]               = "aspect_ratio_min";
static const char conf_key_aspect_ratio_max[]               = "aspect_ratio_max";
static const char conf_key_curvature_min[]                  = "curvature_min";
static const char conf_key_curvature_max[]                  = "curvature_max";
static const char conf_key_curvature_x_min[]                = "curvature_x_min";
static const char conf_key_curvature_x_max[]                = "curvature_x_max";
static const char conf_key_curvature_y_min[]                = "curvature_y_min";
static const char conf_key_curvature_y_max[]                = "curvature_y_max";
static const char conf_key_complexity_min[]                 = "complexity_min";
static const char conf_key_complexity_max[]                 = "complexity_max";
static const char conf_key_intensity_10_min[]               = "intensity_10_min";
static const char conf_key_intensity_10_max[]               = "intensity_10_max";
static const char conf_key_intensity_25_min[]               = "intensity_25_min";
static const char conf_key_intensity_25_max[]               = "intensity_25_max";
static const char conf_key_intensity_50_min[]               = "intensity_50_min";
static const char conf_key_intensity_50_max[]               = "intensity_50_max";
static const char conf_key_intensity_75_min[]               = "intensity_75_min";
static const char conf_key_intensity_75_max[]               = "intensity_75_max";
static const char conf_key_intensity_90_min[]               = "intensity_90_min";
static const char conf_key_intensity_90_max[]               = "intensity_90_max";
static const char conf_key_intensity_user_min[]             = "intensity_user_min";
static const char conf_key_intensity_user_max[]             = "intensity_user_max";
static const char conf_key_intensity_sum_min[]              = "intensity_sum_min";
static const char conf_key_intensity_sum_max[]              = "intensity_sum_max";
static const char conf_key_centroid_dist_min[]              = "centroid_dist_min";
static const char conf_key_centroid_dist_max[]              = "centroid_dist_max";
static const char conf_key_boundary_dist_min[]              = "boundary_dist_min";
static const char conf_key_boundary_dist_max[]              = "boundary_dist_max";
static const char conf_key_convex_hull_dist_min[]           = "convex_hull_dist_min";
static const char conf_key_convex_hull_dist_max[]           = "convex_hull_dist_max";
static const char conf_key_angle_diff_min[]                 = "angle_diff_min";
static const char conf_key_angle_diff_max[]                 = "angle_diff_max";
static const char conf_key_aspect_diff_min[]                = "aspect_diff_min";
static const char conf_key_aspect_diff_max[]                = "aspect_diff_max";
static const char conf_key_area_ratio_min[]                 = "area_ratio_min";
static const char conf_key_area_ratio_max[]                 = "area_ratio_max";
static const char conf_key_intersection_over_area_min[]     = "intersection_over_area_min";
static const char conf_key_intersection_over_area_max[]     = "intersection_over_area_max";
static const char conf_key_curvature_ratio_min[]            = "curvature_ratio_min";
static const char conf_key_curvature_ratio_max[]            = "curvature_ratio_max";
static const char conf_key_complexity_ratio_min[]           = "complexity_ratio_min";
static const char conf_key_complexity_ratio_max[]           = "complexity_ratio_max";
static const char conf_key_percentile_intensity_ratio_min[] = "percentile_intensity_ratio_min";
static const char conf_key_percentile_intensity_ratio_max[] = "percentile_intensity_ratio_max";
static const char conf_key_interest_min[]                   = "interest_min";
static const char conf_key_interest_max[]                   = "interest_max";

//
// WWMCA specific parameter key names
//

static const char conf_key_variable_name[]   = "variable_name";
static const char conf_key_units[]           = "units";
static const char conf_key_long_name[]       = "long_name";
static const char conf_key_max_minutes[]     = "max_minutes";
static const char conf_key_swap_endian[]     = "swap_endian";
static const char conf_key_write_pixel_age[] = "write_pixel_age";

//
// Series-Analysis specific parameter key names
//

static const char conf_key_output_stats[] = "output_stats";
static const char conf_key_block_size[]   = "block_size";

//
// Plot-Point-Obs specific parameter values names
//

static const char conf_key_grid_data[]      = "grid_data";
static const char conf_key_point_data[]     = "point_data";
static const char conf_key_msg_typ[]        = "msg_typ";
static const char conf_key_obs_gc[]         = "obs_gc";
static const char conf_key_elv_thresh[]     = "elv_thresh";
static const char conf_key_hgt_thresh[]     = "hgt_thresh";
static const char conf_key_prs_thresh[]     = "prs_thresh";
static const char conf_key_dotsize[]        = "dotsize";
static const char conf_key_fill_color[]     = "fill_color";
static const char conf_key_fill_plot_info[] = "fill_plot_info";
static const char conf_key_grid_plot_info[] = "grid_plot_info";

//
// MET-TC specific parameter key names
//

static const char conf_key_n_bins[]                   = "n_bins";
static const char conf_key_storm_id[]                 = "storm_id";
static const char conf_key_basin[]                    = "basin";
static const char conf_key_cyclone[]                  = "cyclone";
static const char conf_key_storm_name[]               = "storm_name";
static const char conf_key_init_beg[]                 = "init_beg";
static const char conf_key_init_end[]                 = "init_end";
static const char conf_key_init_inc[]                 = "init_inc";
static const char conf_key_init_exc[]                 = "init_exc";
static const char conf_key_init_hour[]                = "init_hour";
static const char conf_key_valid_beg[]                = "valid_beg";
static const char conf_key_valid_end[]                = "valid_end";
static const char conf_key_valid_inc[]                = "valid_inc";
static const char conf_key_valid_exc[]                = "valid_exc";
static const char conf_key_valid_hour[]               = "valid_hour";
static const char conf_key_write_valid[]              = "write_valid";
static const char conf_key_lead[]                     = "lead";
static const char conf_key_lead_req[]                 = "lead_req";
static const char conf_key_init_mask[]                = "init_mask";
static const char conf_key_valid_mask[]               = "valid_mask";
static const char conf_key_check_dup[]                = "check_dup";
static const char conf_key_interp12[]                 = "interp12";
static const char conf_key_consensus[]                = "consensus";
static const char conf_key_members[]                  = "members";
static const char conf_key_required[]                 = "required";
static const char conf_key_min_req[]                  = "min_req";
static const char conf_key_diag_required[]            = "diag_required";
static const char conf_key_min_diag_req[]             = "diag_min_req";
static const char conf_key_write_members[]            = "write_members";
static const char conf_key_lag_time[]                 = "lag_time";
static const char conf_key_best_technique[]           = "best_technique";
static const char conf_key_best_baseline[]            = "best_baseline";
static const char conf_key_oper_technique[]           = "oper_technique";
static const char conf_key_oper_baseline[]            = "oper_baseline";
static const char conf_key_anly_track[]               = "anly_track";
static const char conf_key_match_points[]             = "match_points";
static const char conf_key_dland_file[]               = "dland_file";
static const char conf_key_basin_file[]               = "basin_file";
static const char conf_key_track_watch_warn[]         = "track_watch_warn";
static const char conf_key_watch_warn[]               = "watch_warn";
static const char conf_key_diag_info_map[]            = "diag_info_map";
static const char conf_key_diag_source[]              = "diag_source";
static const char conf_key_track_source[]             = "track_source";
static const char conf_key_field_source[]             = "field_source";
static const char conf_key_match_to_track[]           = "match_to_track";
static const char conf_key_diag_name[]                = "diag_name";
static const char conf_key_diag_convert_map[]         = "diag_convert_map";
static const char conf_key_basin_map[]                = "basin_map";
static const char conf_key_time_offset[]              = "time_offset";
static const char conf_key_amodel[]                   = "amodel";
static const char conf_key_bmodel[]                   = "bmodel";
static const char conf_key_column_thresh_name[]       = "column_thresh_name";
static const char conf_key_column_thresh_val[]        = "column_thresh_val";
static const char conf_key_column_str_name[]          = "column_str_name";
static const char conf_key_column_str_val[]           = "column_str_val";
static const char conf_key_column_str_exc_name[]      = "column_str_exc_name";
static const char conf_key_column_str_exc_val[]       = "column_str_exc_val";
static const char conf_key_init_thresh_name[]         = "init_thresh_name";
static const char conf_key_init_thresh_val[]          = "init_thresh_val";
static const char conf_key_init_str_name[]            = "init_str_name";
static const char conf_key_init_str_val[]             = "init_str_val";
static const char conf_key_init_str_exc_name[]        = "init_str_exc_name";
static const char conf_key_init_str_exc_val[]         = "init_str_exc_val";
static const char conf_key_diag_thresh_name[]         = "diag_thresh_name";
static const char conf_key_diag_thresh_val[]          = "diag_thresh_val";
static const char conf_key_init_diag_thresh_name[]    = "init_diag_thresh_name";
static const char conf_key_init_diag_thresh_val[]     = "init_diag_thresh_val";
static const char conf_key_water_only[]               = "water_only";
static const char conf_key_rirw_track[]               = "rirw.track";
static const char conf_key_rirw_time_adeck[]          = "rirw.adeck.time";
static const char conf_key_rirw_time_bdeck[]          = "rirw.bdeck.time";
static const char conf_key_rirw_exact_adeck[]         = "rirw.adeck.exact";
static const char conf_key_rirw_exact_bdeck[]         = "rirw.bdeck.exact";
static const char conf_key_rirw_thresh_adeck[]        = "rirw.adeck.thresh";
static const char conf_key_rirw_thresh_bdeck[]        = "rirw.bdeck.thresh";
static const char conf_key_landfall[]                 = "landfall";
static const char conf_key_landfall_beg[]             = "landfall_beg";
static const char conf_key_landfall_end[]             = "landfall_end";
static const char conf_key_event_equal[]              = "event_equal";
static const char conf_key_event_equal_lead[]         = "event_equal_lead";
static const char conf_key_out_init_mask[]            = "out_init_mask";
static const char conf_key_out_valid_mask[]           = "out_valid_mask";
static const char conf_key_filter[]                   = "filter";
static const char conf_key_dland_thresh[]             = "dland_thresh";

//
// TC-Gen specific parameter key names
//

static const char conf_key_init_freq[]                       = "init_freq";
static const char conf_key_valid_freq[]                      = "valid_freq";
static const char conf_key_fcst_hr_window[]                  = "fcst_hr_window";
static const char conf_key_min_duration[]                    = "min_duration";
static const char conf_key_fcst_genesis[]                    = "fcst_genesis";
static const char conf_key_best_genesis[]                    = "best_genesis";
static const char conf_key_technique[]                       = "technique";
static const char conf_key_category[]                        = "category";
static const char conf_key_vmax_thresh[]                     = "vmax_thresh";
static const char conf_key_mslp_thresh[]                     = "mslp_thresh";
static const char conf_key_basin_mask[]                      = "basin_mask";
static const char conf_key_genesis_match_point_to_track[]    = "genesis_match_point_to_track";
static const char conf_key_genesis_match_radius[]            = "genesis_match_radius";
static const char conf_key_genesis_match_window[]            = "genesis_match_window";
static const char conf_key_dev_hit_radius[]                  = "dev_hit_radius";
static const char conf_key_dev_hit_window[]                  = "dev_hit_window";
static const char conf_key_ops_hit_window[]                  = "ops_hit_window";
static const char conf_key_discard_init_post_genesis_flag[]  = "discard_init_post_genesis_flag";
static const char conf_key_dev_method_flag[]                 = "dev_method_flag";
static const char conf_key_ops_method_flag[]                 = "ops_method_flag";
static const char conf_key_prob_genesis_thresh[]             = "prob_genesis_thresh";
static const char conf_key_fcst_fy_oy[]                      = "fcst_fy_oy";
static const char conf_key_fcst_fy_on[]                      = "fcst_fy_on";
static const char conf_key_fcst_tracks[]                     = "fcst_tracks";
static const char conf_key_best_fy_oy[]                      = "best_fy_oy";
static const char conf_key_best_fn_oy[]                      = "best_fn_oy";
static const char conf_key_best_tracks[]                     = "best_tracks";
static const char conf_key_valid_minus_genesis_diff_thresh[] = "valid_minus_genesis_diff_thresh";
static const char conf_key_best_unique_flag[]                = "best_unique_flag";
static const char conf_key_nc_pairs_grid[]                   = "nc_pairs_grid";

//
// TC-RMW specific parameter key names
//

static const char conf_key_n_range[]     = "n_range";
static const char conf_key_n_azimuth[]   = "n_azimuth";
static const char conf_key_delta_range[] = "delta_range_km";
static const char conf_key_rmw_scale[]   = "rmw_scale";
static const char conf_key_compute_tangential_and_radial_winds[] = "compute_tangential_and_radial_winds";
static const char conf_key_radial_velocity_field_name[] = "radial_velocity_field_name";
static const char conf_key_tangential_velocity_field_name[] = "tangential_velocity_field_name";
static const char conf_key_radial_velocity_long_field_name[] = "radial_velocity_long_field_name";
static const char conf_key_tangential_velocity_long_field_name[] = "tangential_velocity_long_field_name";

//
// TC-Diag specific parameter key names
//

static const char conf_key_domain_info[]            = "domain_info";
static const char conf_key_domain[]                 = "domain";
static const char conf_key_diag_script[]            = "diag_script";
static const char conf_key_override_diags[]         = "override_diags";
static const char conf_key_vortex_removal[]         = "vortex_removal";
static const char conf_key_one_time_per_file_flag[] = "one_time_per_file_flag";
static const char conf_key_output_base_format[]     = "output_base_format";
static const char conf_key_nc_cyl_grid_flag[]       = "nc_cyl_grid_flag";
static const char conf_key_nc_diag_flag[]           = "nc_diag_flag";
static const char conf_key_cira_diag_flag[]         = "cira_diag_flag";

//
// Parameter value names common to multiple tools
//

// File types
static const char conf_val_grib1         [] = "GRIB1";
static const char conf_val_grib2         [] = "GRIB2";
static const char conf_val_netcdf_met    [] = "NETCDF_MET";
static const char conf_val_netcdf_wrf    [] = "NETCDF_WRF";
static const char conf_val_netcdf_pint   [] = "NETCDF_PINT";
static const char conf_val_netcdf_nccf   [] = "NETCDF_NCCF";
static const char conf_val_netcdf_ugrid  [] = "NETCDF_UGRID";
static const char conf_val_python_numpy  [] = "PYTHON_NUMPY";
static const char conf_val_python_xarray [] = "PYTHON_XARRAY";

// Output flag values: NONE, BOTH, STAT
static const char conf_val_none[] = "NONE";
static const char conf_val_both[] = "BOTH";
static const char conf_val_stat[] = "STAT";

// Field types: NONE, BOTH, FCST, OBS
static const char conf_val_fcst[] = "FCST";
static const char conf_val_obs[]  = "OBS";

// Grid shapes:
static const char conf_val_circle[] = "CIRCLE";
static const char conf_val_square[] = "SQUARE";

// Set Logic types: NONE, UNION, INTERSECTION, SYMDIFF
static const char conf_val_union[]        = "UNION";
static const char conf_val_intersection[] = "INTERSECTION";
static const char conf_val_symdiff[]      = "SYMDIFF";

// Track types: NONE, BOTH, ADECK, BDECK
static const char conf_val_adeck[] = "ADECK";
static const char conf_val_bdeck[] = "BDECK";

// Interp12 Types: NONE, FILL, REPLACE
static const char conf_val_fill[]    = "FILL";
static const char conf_val_replace[] = "REPLACE";

// Bootstrapping interval type
static const char conf_val_pctile[] = "PCTILE";
static const char conf_val_bca[]    = "BCA";

// Grid weight flag values
static const char conf_val_cos_lat[]   = "COS_LAT";
static const char conf_val_area[]      = "AREA";
static const char conf_val_area_cntr[] = "AREA_CNTR";

// Point weight flag values
static const char conf_val_sid[]     = "SID";
static const char conf_val_kde[]     = "KDE";

// Duplicate flag values
static const char conf_val_unique[] = "UNIQUE";

// Obs Summary values
static const char conf_val_nearest[] = "NEAREST";
static const char conf_val_single[]  = "SINGLE";
static const char conf_val_min[]     = "MIN";
static const char conf_val_max[]     = "MAX";
static const char conf_val_uw_mean[] = "UW_MEAN";
static const char conf_val_dw_mean[] = "DW_MEAN";
static const char conf_val_median[]  = "MEDIAN";
static const char conf_val_perc[]    = "PERC";

//
// Wavelet-Stat specific parameter value names
//

// Grid decomposition flag values
static const char conf_val_auto[] = "AUTO";
static const char conf_val_tile[] = "TILE";
static const char conf_val_pad[]  = "PAD";

// Supported wavelet types
static const char conf_val_haar[]         = "HAAR";
static const char conf_val_haar_cntr[]    = "HAAR_CNTR";
static const char conf_val_daub[]         = "DAUB";
static const char conf_val_daub_cntr[]    = "DAUB_CNTR";
static const char conf_val_bspline[]      = "BSPLINE";
static const char conf_val_bspline_cntr[] = "BSPLINE_CNTR";

//
// MODE specific parameter value names
//

// Merging options
static const char conf_val_thresh[] = "THRESH";
static const char conf_val_engine[] = "ENGINE";

// Matching options
static const char conf_val_merge_both[] = "MERGE_BOTH";
static const char conf_val_merge_fcst[] = "MERGE_FCST";
static const char conf_val_no_merge[]   = "NO_MERGE";

//
// Grid-Diag specific parameter value names
//

// Power spectrum missing flag values
static const char conf_val_mean[]  = "MEAN";
static const char conf_val_value[] = "VALUE";

////////////////////////////////////////////////////////////////////////

// Default GRIB version 1 parameters
// For details, refer to:
//    http://www.nco.ncep.noaa.gov/pmb/docs/on388/table2.html
static const int default_grib1_ptv = 2;
static const int default_grib1_center = 7;
static const int default_grib1_subcenter = 1;

////////////////////////////////////////////////////////////////////////

#endif   //  __CONFIG_CONSTANTS_H__

////////////////////////////////////////////////////////////////////////
