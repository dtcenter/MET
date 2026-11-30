////////////////////////////////////////////////////////////////////////
// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*
// ** Copyright UCAR (c) 1992 - 2026
// ** University Corporation for Atmospheric Research (UCAR)
// ** National Center for Atmospheric Research (NCAR)
// ** Research Applications Lab (RAL)
// ** P.O.Box 3000, Boulder, Colorado, 80307-3000, USA
// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*

////////////////////////////////////////////////////////////////////////

#ifndef __CONFIG_UTIL_H__
#define __CONFIG_UTIL_H__

////////////////////////////////////////////////////////////////////////

#include "string"
#include "vector"
#include "map"

#include "config_constants.h"
#include "config_file.h"
#include "data_file_type.h"
#include "config_gaussian.h"
#include "normalize.h"

////////////////////////////////////////////////////////////////////////

static const char conf_key_old_prepbufr_map[] = "obs_prefbufr_map";    // for backward compatibility

////////////////////////////////////////////////////////////////////////

extern ConcatString    parse_conf_version(Dictionary *dict);
extern ConcatString    parse_conf_string(
                          Dictionary *dict,
                          const char *,
                          bool check_empty=true);
extern GrdFileType     parse_conf_file_type(Dictionary *dict,
                          bool search_parent=default_dictionary_search_parent);
extern std::map<STATLineType,STATOutputType>
                       parse_conf_output_flag(
                          Dictionary *dict,
                          const STATLineType *, int);
extern std::map<STATLineType,StringArray>
                       parse_conf_output_stats(Dictionary *dict);
extern int             parse_conf_n_vx(Dictionary *dict);
extern Dictionary      parse_conf_i_vx_dict(
                          Dictionary *dict,
                          int index);
extern StringArray     parse_conf_tc_model(
                          Dictionary *dict,
                          bool error_out=default_dictionary_error_out);
extern StringArray     parse_conf_message_type(
                          Dictionary *dict,
                          bool error_out=default_dictionary_error_out);
extern StringArray     parse_conf_sid_list(
                          Dictionary *dict,
                          const char *);
extern MaskSID         parse_sid_mask(const ConcatString &);
extern StringArray     parse_sid_mask_as_list(const ConcatString &);
extern std::vector<MaskLatLon>
                       parse_conf_llpnt_mask(Dictionary *dict);
extern SingleThresh    parse_conf_quality_mark_thresh(Dictionary *dict);
extern StringArray     parse_conf_obs_qty_inc(Dictionary *dict);
extern StringArray     parse_conf_obs_qty_exc(Dictionary *dict);
extern NumArray        parse_conf_ci_alpha(Dictionary *dict);
extern NumArray        parse_conf_eclv_points(Dictionary *dict);
extern ClimoCDFInfo    parse_conf_climo_cdf(Dictionary *dict);
extern TimeSummaryInfo parse_conf_time_summary(Dictionary *dict);
extern std::map<ConcatString,ConcatString>
                       parse_conf_key_value_map(
                          Dictionary *dict,
                          const char *conf_key_map_name,
                          const char *caller=nullptr);
extern std::map<ConcatString,StringArray>
                       parse_conf_key_values_map(
                          Dictionary *dict,
                          const char *conf_key_map_name,
                          const char *caller=nullptr);
extern void            parse_add_conf_key_value_map(
                          Dictionary *dict,
                          const char *conf_key_map_name,
                          std::map<ConcatString,ConcatString> *m);
extern void            parse_add_conf_key_values_map(
                          Dictionary *dict,
                          const char *conf_key_map_name,
                          std::map<ConcatString,StringArray> *m,
                          const char *caller=nullptr);
extern std::map<ConcatString,ConcatString>
                       parse_conf_message_type_map(Dictionary *dict);
extern std::map<ConcatString,StringArray>
                       parse_conf_message_type_group_map(Dictionary *dict);
extern std::map<ConcatString,StringArray>
                       parse_conf_metadata_map(Dictionary *dict);
extern std::map<ConcatString,ConcatString>
                       parse_conf_obs_name_map(Dictionary *dict);
extern std::map<ConcatString,StringArray>
                       parse_conf_obs_to_qc_map(Dictionary *dict);
extern std::map<ConcatString,UserFunc_1Arg>
                       parse_conf_key_convert_map(
                          Dictionary *dict,
                          const char *conf_key_map_name,
                          const char *caller=nullptr);
extern std::map<ConcatString,ThreshArray>
                       parse_conf_thresh_map(
                          Dictionary *dict,
                          const char *conf_key_map_name,
                          const char *conf_key_map_val);
extern std::map<ConcatString,StringArray>
                       parse_conf_string_map(
                          Dictionary *dict,
                          const char *conf_key_map_name,
                          const char *conf_key_map_val);
extern BootInfo        parse_conf_boot(Dictionary *dict);
extern RegridInfo      parse_conf_regrid(
                          Dictionary *dict,
                          RegridInfo *default_info=nullptr,
                          bool error_out=default_dictionary_error_out);
extern InterpInfo      parse_conf_interp(Dictionary *dict, const char *);
extern NbrhdInfo       parse_conf_nbrhd(Dictionary *dict, const char *);
extern EASProbInfo     parse_conf_eas_prob(Dictionary *dict);
extern HiRAInfo        parse_conf_hira(Dictionary *dict);
extern GridWeightType  parse_conf_grid_weight_flag(Dictionary *dict);
extern DuplicateType   parse_conf_duplicate_flag(Dictionary *dict);
extern ObsSummary      parse_conf_obs_summary(Dictionary *dict);
extern ConcatString    parse_conf_tmp_dir(Dictionary *dict);
extern GridDecompType  parse_conf_grid_decomp_flag(Dictionary *dict);
extern WaveletType     parse_conf_wavelet_type(Dictionary *dict);
extern PlotInfo        parse_conf_plot_info(Dictionary *dict);
extern std::map<ConcatString,ThreshArray>
                       parse_conf_filter_attr_map(Dictionary *dict);
extern void            parse_conf_range_int(Dictionary *dict, int &beg, int &end);
extern void            parse_conf_range_double(Dictionary *dict, double &beg, double &end);
extern StringArray     parse_conf_ens_member_ids(Dictionary *dict);
extern NormalizeType   parse_conf_normalize(Dictionary *dict);
extern ConcatString    parse_conf_ugrid_coordinates_file(Dictionary *dict);
extern ConcatString    parse_conf_ugrid_dataset(Dictionary *dict);
extern ConcatString    parse_conf_ugrid_map_config(Dictionary *dict);
extern double          parse_conf_ugrid_max_distance_km(Dictionary *dict);
extern void            check_ugrid_method(InterpMthd, UGridInterpUse, const char *caller);
extern void            parse_add_conf_ugrid_metadata_map(
                          Dictionary *dict,
                          std::map<ConcatString,StringArray> *m);
extern SurfaceInfo     parse_conf_surface_info(Dictionary *dict);
extern void            parse_conf_topo_mask_interp(Dictionary *dict, SurfaceInfo &);
extern WindMetadata    parse_conf_wind_metadata(Dictionary *dict);

extern void         check_full_grid_mask(StringArray &, const StringArray *,
                                         const StringArray *,
                                         const std::vector<MaskLatLon> *);
extern void         check_mask_names(const StringArray &);

extern void         check_climo_n_vx(Dictionary *dict, const int);

extern InterpMthd   int_to_interpmthd(int);
extern void         check_mctc_thresh(const ThreshArray &);

extern const char * statlinetype_to_string(const STATLineType);
extern void         statlinetype_to_string(const STATLineType, char *);
extern STATLineType string_to_statlinetype(const char *);

extern const char *     bootintervaltype_to_string(const BootIntervalType);
extern BootIntervalType string_to_bootintervaltype(const char *);

extern FieldType    int_to_fieldtype(int);
extern ConcatString fieldtype_to_string(FieldType);

extern GridTemplateFactory::GridTemplates int_to_gridtemplate(int);

extern SetLogic     int_to_setlogic(int);
extern SetLogic     string_to_setlogic(const char *);
extern ConcatString setlogic_to_string(SetLogic);
extern ConcatString setlogic_to_abbr(SetLogic);
extern ConcatString setlogic_to_symbol(SetLogic);

extern SetLogic     check_setlogic(SetLogic, SetLogic);

extern TrackType    int_to_tracktype(int);
extern TrackType    string_to_tracktype(const char *);
extern ConcatString tracktype_to_string(TrackType);

extern DiagType     string_to_diagtype(const char *);
extern ConcatString diagtype_to_string(DiagType);

extern Interp12Type int_to_interp12type(int);
extern Interp12Type string_to_interp12type(const char *);
extern ConcatString interp12type_to_string(Interp12Type);

extern MergeType    int_to_mergetype(int);
extern ConcatString mergetype_to_string(MergeType);

extern ConcatString obssummary_to_string(ObsSummary, int);

extern MatchType    int_to_matchtype(int);
extern ConcatString matchtype_to_string(MatchType);

extern DistType     int_to_disttype(int);
extern DistType     string_to_disttype(const char *);
extern ConcatString disttype_to_string(DistType);
extern ConcatString dist_to_string(DistType, const NumArray &);

extern ConcatString griddecomptype_to_string(GridDecompType);
extern ConcatString wavelettype_to_string(WaveletType);

extern MissingDataType int_to_missingdatatype(int);
extern ConcatString missingdatatype_to_string(MissingDataType);

extern int parse_conf_percentile(Dictionary *dict);
extern PowerSpectrumInfo parse_conf_power_spectrum(Dictionary *dict);

extern void python_compile_error(const char *caller=nullptr);
extern void ugrid_compile_error(const char *caller=nullptr);

///////////////////////////////////////////////////////////////////////////////

#endif   /*  __CONFIG_UTIL_H__  */

////////////////////////////////////////////////////////////////////////
