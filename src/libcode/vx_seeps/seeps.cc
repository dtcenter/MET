// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*
// ** Copyright UCAR (c) 1992 - 2026
// ** University Corporation for Atmospheric Research (UCAR)
// ** National Center for Atmospheric Research (NCAR)
// ** Research Applications Lab (RAL)
// ** P.O.Box 3000, Boulder, Colorado, 80307-3000, USA
// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*


////////////////////////////////////////////////////////////////////////


#include <memory>
#include <iostream>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <cmath>
#include <time.h>

#include <netcdf>

#include "file_exists.h"

#include "string_fxns.h"
#include "vx_log.h"
#include "nc_utils.h"
#include "seeps.h"

using namespace std;
using namespace netCDF;


////////////////////////////////////////////////////////////////////////

bool standalone_debug_seeps = false;

static std::unique_ptr<SeepsClimo> seeps_climo;
static std::map<int,std::unique_ptr<SeepsClimoGrid>> seeps_climo_grid_map_00;

static const char *var_name_sid       = "sid";
static const char *var_name_lat       = "lat";
static const char *var_name_lon       = "lon";
static const char *var_name_elv       = "elv";

static const char *dim_name_lat       = "latitude";
static const char *dim_name_lon       = "longitude";

double weighted_average(double, double, double, double);

////////////////////////////////////////////////////////////////////////

SeepsClimo *get_seeps_climo(const ConcatString &seeps_point_climo_name) {
   if (! seeps_climo) seeps_climo = std::make_unique<SeepsClimo>(seeps_point_climo_name);
   return seeps_climo.get();
}

////////////////////////////////////////////////////////////////////////

void release_seeps_climo() {
   seeps_climo.reset();
}

////////////////////////////////////////////////////////////////////////

//
// Unlike the point climatology, which holds both 00 and 12 UTC records and
// selects between them by hour, the gridded climatology file defines only the
// 00 UTC fields. There is therefore no hour to select, and the cache below is
// keyed by month alone.
//

SeepsClimoGrid *get_seeps_climo_grid(int month, const ConcatString &seeps_grid_climo_name) {

   if (seeps_climo_grid_map_00.count(month) == 0) {
      seeps_climo_grid_map_00[month] =
         std::make_unique<SeepsClimoGrid>(month, seeps_grid_climo_name);
   }

   return seeps_climo_grid_map_00[month].get();
}

////////////////////////////////////////////////////////////////////////

void release_seeps_climo_grid() {

   seeps_climo_grid_map_00.clear();
}

////////////////////////////////////////////////////////////////////////

double weighted_average(double v1, double w1, double v2, double w2) {
   return(is_bad_data(v1) || is_bad_data(v2) ?
          bad_data_double :
          v1 * w1 + v2 * w2);
}

////////////////////////////////////////////////////////////////////////
//
// Map a precipitation amount to its SEEPS category using the
// climatological light and heavy thresholds:
//   0 = dry, 1 = light, 2 = heavy
//
// The two comparisons are summed rather than chained so that the result
// is identical to the previous expression for every input, including any
// case where t1 and t2 are not in ascending order.
//
////////////////////////////////////////////////////////////////////////

static int seeps_category(double p, double t1, double t2) {
   return (p > t1 ? 1 : 0) + (p > t2 ? 1 : 0);
}

////////////////////////////////////////////////////////////////////////

void SeepsAggScore::clear() {

   // Syntax used to define SEEPS obs/fcast categories (s_* or c_*)
   // o{d|l|h} : obs   in {dry(0)|light(1)|heavy(2)} category
   // f{d|l|h} : fcsts in {dry(0)|light(1)|heavy(2)} category

   n_obs = 0;

   c_odfl = 0;
   c_odfh = 0;
   c_olfd = 0;
   c_olfh = 0;
   c_ohfd = 0;
   c_ohfl = 0;

   pv1 = 0.0;
   pv2 = 0.0;
   pv3 = 0.0;

   pf1 = 0.0;
   pf2 = 0.0;
   pf3 = 0.0;

   mean_fcst = bad_data_double;
   mean_obs  = bad_data_double;

   score     = bad_data_double;
   score_wgt = bad_data_double;

}

////////////////////////////////////////////////////////////////////////

SeepsAggScore & SeepsAggScore::operator+=(const SeepsAggScore &c) {
   const char *method_name = "SeepsAggScore::operator+=() -> ";

   // Check for degenerate case
   if(n_obs == 0 && c.n_obs == 0) return *this;

   // Compute weights
   double w1 = (double)   n_obs / (n_obs + c.n_obs);
   double w2 = (double) c.n_obs / (n_obs + c.n_obs);

   // Increment number of obs
   n_obs += c.n_obs;

   // Increment counts
   c_odfl += c.c_odfl;
   c_odfh += c.c_odfh;
   c_olfd += c.c_olfd;
   c_olfh += c.c_olfh;
   c_ohfd += c.c_ohfd;
   c_ohfl += c.c_ohfl;
   mlog << Debug(9) << method_name
        << "c_odfl, c_odfh => "
        << c_odfl << " " << c_odfh << "\n";

   pv1 = weighted_average(pv1, w1, c.pv1, w2);
   pv2 = weighted_average(pv2, w1, c.pv2, w2);
   pv3 = weighted_average(pv3, w1, c.pv3, w2);

   pf1 = weighted_average(pf1, w1, c.pf1, w2);
   pf2 = weighted_average(pf2, w1, c.pf2, w2);
   pf3 = weighted_average(pf3, w1, c.pf3, w2);

   mean_fcst = weighted_average(mean_fcst, w1, c.mean_fcst, w2);
   mean_obs  = weighted_average(mean_obs,  w1, c.mean_obs,  w2);

   score     = weighted_average(score,     w1, c.score,     w2);
   score_wgt = weighted_average(score_wgt, w1, c.score_wgt, w2);

   return *this;
}

////////////////////////////////////////////////////////////////////////
//
// Increment the count (c_*) for the off-diagonal
// forecast/observation category of a SEEPS pair.
// Return false for pairs on the diagonal or with invalid categories.
//
////////////////////////////////////////////////////////////////////////

bool SeepsAggScore::inc_category(int fcst_cat, int obs_cat) {
   bool status = true;

   if     (fcst_cat == 0 && obs_cat == 1) c_olfd++;
   else if(fcst_cat == 0 && obs_cat == 2) c_ohfd++;
   else if(fcst_cat == 1 && obs_cat == 0) c_odfl++;
   else if(fcst_cat == 1 && obs_cat == 2) c_ohfl++;
   else if(fcst_cat == 2 && obs_cat == 0) c_odfh++;
   else if(fcst_cat == 2 && obs_cat == 1) c_olfh++;
   else status = false;

   return status;
}

////////////////////////////////////////////////////////////////////////

SeepsClimoBase::SeepsClimoBase(const ConcatString &seeps_climo_name) :
   climo_file_name{seeps_climo_name} {

   SeepsClimoBase::clear();

}

////////////////////////////////////////////////////////////////////////

SeepsClimoBase::~SeepsClimoBase() {
   SeepsClimoBase::clear();
}

////////////////////////////////////////////////////////////////////////

void SeepsClimoBase::clear() {
   filtered_count = 0;
   seeps_p1_thresh.clear();
}

////////////////////////////////////////////////////////////////////////

ConcatString SeepsClimoBase::get_climo_filename(const ConcatString &env_climo_name,
                                                const char *def_climo_name) {
   ConcatString log_seeps_filename;
   ConcatString seeps_filename;
   const char *method_name = "SeepsClimoBase::get_climo_filename() -> ";

   // Use the environment variable, if set.
   bool use_env = get_env(env_climo_name.c_str(), seeps_filename);
   if(!use_env) {
      seeps_filename = climo_file_name.nonempty() ? climo_file_name : def_climo_name;
   }
   seeps_filename = replace_path(seeps_filename);

   seeps_ready = file_exists(seeps_filename.c_str());
   if (seeps_ready) {
      mlog << Debug(7) << method_name
           << "SEEPS climo name=\""
           << seeps_filename.c_str() << "\"\n";
   }
   else {
      ConcatString message = "";
      ConcatString message2 = "";
      if (use_env) {
         message.add("from the environment variable ");
         message.add(env_climo_name);
         message2.add("Correct the environment variable");
      }
      else {
         message.add(climo_file_name.nonempty()
                     ? "from the configuration" : "from the default");
         message2.add("Correct the configuration");
      }
      mlog << Warning << "\n" << method_name
           << "The SEEPS climo name \"" << seeps_filename.c_str()
           << "\" " << message << " does not exist!\n"
           << message2 << " to set its location "
           << "or disable output for SEEPS and SEEPS_MPR.\n\n";
      exit(1);
   }

   return seeps_filename;
}

////////////////////////////////////////////////////////////////////////

void SeepsClimoBase::set_p1_thresh(const SingleThresh &p1_thresh) {
   seeps_p1_thresh = p1_thresh;
}


////////////////////////////////////////////////////////////////////////


SeepsClimo::SeepsClimo(const ConcatString &seeps_climo_name) : SeepsClimoBase{seeps_climo_name} {

   SeepsClimo::clear();
   ConcatString seeps_name = get_climo_filename(SeepsClimo::get_env_climo_name(),
                                                SeepsClimo::get_def_climo_name());
   if (file_exists(seeps_name.c_str())) SeepsClimo::read_seeps_climo_grid(seeps_name);

}

////////////////////////////////////////////////////////////////////////

SeepsClimo::~SeepsClimo() {
   SeepsClimo::clear();
}

////////////////////////////////////////////////////////////////////////

void SeepsClimo::clear() {
   SeepsClimoBase::clear();

   seeps_score_00_map.clear();
   seeps_score_12_map.clear();
};

////////////////////////////////////////////////////////////////////////

std::unique_ptr<SeepsClimoRecord> SeepsClimo::create_climo_record(
      int sid, double lat, double lon, double elv,
      const SeepsClimoBuffers &buf) {
   int offset;
   auto record = std::make_unique<SeepsClimoRecord>();
   const char *method_name = "SeepsClimo::create_climo_record() -> ";
   
   record->sid = sid;
   record->lat = lat;
   record->lon = lon;
   record->elv = elv;
   if (standalone_debug_seeps && SAMPLE_STATION_ID == sid) {
      cout << method_name
           << "sid=" << sid << ", lat=" << lat
           << ", lon=" << lon << ", elv=" << elv
           << "\n";
   }
   for (int idx=0; idx<SEEPS_MONTH; idx++) {
      record->p1[idx] = buf.p1[idx];
      record->p2[idx] = buf.p2[idx];
      record->t1[idx] = buf.t1[idx];
      record->t2[idx] = buf.t2[idx];

      if (standalone_debug_seeps && SAMPLE_STATION_ID == sid) {
         cout << method_name
              << str_format("\t%2d: %6.3f %6.3f  %6.3f %6.3f   ",
                            (idx+1), record->p1[idx], record->p2[idx],
                            record->t1[idx], record->t2[idx]);
      }
      for (int idx_m=0; idx_m<SEEPS_MATRIX_SIZE; idx_m++) {
         offset = idx*SEEPS_MATRIX_SIZE + idx_m;
         record->scores[idx][idx_m] = buf.scores[offset];
         if (standalone_debug_seeps && SAMPLE_STATION_ID == sid) {
            cout << method_name
                 << str_format(" %.3f", record->scores[idx][idx_m]);
         }
      }
      if (standalone_debug_seeps && SAMPLE_STATION_ID == sid) cout << "\n";
   }

   return record;
}

////////////////////////////////////////////////////////////////////////

std::unique_ptr<SeepsRecord> SeepsClimo::get_record(int sid, int month, int hour) {
   std::unique_ptr<SeepsRecord> record;
   const char *method_name = "SeepsClimo::get_record() -> ";

   if (is_seeps_ready()) {
      const SeepsClimoRecord *climo_record = nullptr;
      std::map<int,std::unique_ptr<SeepsClimoRecord>>::iterator it;
      if (hour < 6 || hour >= 18) {
         it = seeps_score_00_map.find(sid);
         if (it != seeps_score_00_map.end()) climo_record = it->second.get();
      }
      else {
         it = seeps_score_12_map.find(sid);
         if (it != seeps_score_12_map.end()) climo_record = it->second.get();
      }
      if (nullptr != climo_record) {
         double p1 = climo_record->p1[month-1];
         double t1 = climo_record->t1[month-1];
         double t2 = climo_record->t2[month-1];

         // MET #3642: Skip stations with missing climatology values
         if (is_bad_data(p1) || is_bad_data(t1) || is_bad_data(t2)) {
            mlog << Debug(7) << method_name
                 << "skipped for missing climatology p1=" << p1
                 << ", t1=" << t1 << ", t2=" << t2 << "\n";
         }
         else if (check_seeps_p1_thresh(p1)) {
            record = std::make_unique<SeepsRecord>();
            record->sid = climo_record->sid;
            record->lat = climo_record->lat;
            record->lon = climo_record->lon;
            record->elv = climo_record->elv;
            record->month = month;
            record->p1 = climo_record->p1[month-1];
            record->p2 = climo_record->p2[month-1];
            record->t1 = climo_record->t1[month-1];
            record->t2 = climo_record->t2[month-1];
            mlog << Debug(9) << method_name
               << "record info: sid, lat, lon, month, p1, p2, t1, t2 => "
               << record->sid << " " << record->lat << " "
               << record->lon << " " << record->month << " "
               << record->p1 << " " << record->p2 << " "
               << record->t1 << " " << record->t2 << "\n";
            for (int idx=0; idx<SEEPS_MATRIX_SIZE; idx++) {
                record->scores[idx] = climo_record->scores[month-1][idx];
                mlog << Debug(7) << method_name
                     << "record info (SEEPS matrix): score => "
                     << record->scores[idx] << "\n";
            }
         }
         else {
            increase_filtered_count();
            mlog << Debug(7) << method_name
                 << "filtered by threshold p1="
                 << climo_record->p1[month-1] << "\n";
         }
      }
   }
   else {
      mlog << Error << "\n" << method_name
           << "The SEEPS point climo data is missing!\n"
           << "Set the " << MET_ENV_SEEPS_POINT_CLIMO_NAME
           << " environment variable to define its location "
           << "or disable output for SEEPS and SEEPS_MPR.\n\n";
      exit(1);
   }
   mlog << Debug(9) << method_name
        << "sid = " << sid
        << ", month = " << month << ", hour = " << hour
        << ", filtered_count = " << get_filtered_count() << "\n";

   return record;
}

////////////////////////////////////////////////////////////////////////

double SeepsClimo::get_seeps_category(int sid, double p_fcst, double p_obs,
                                      int month, int hour) {
   double score = bad_data_double;
   auto record = get_record(sid, month, hour);
   const char *method_name = "SeepsClimo::get_seeps_category() -> ";

   if (nullptr != record) {
      // Determine location in contingency table
      int ic = seeps_category(p_obs,  record->t1, record->t2);
      int jc = seeps_category(p_fcst, record->t1, record->t2);

      score = record->scores[(jc*3)+ic];
      mlog << Debug(9) << method_name
           << "ic, jc, score => "
           << ic << " " << jc << " "
           << score << "\n";
   }

   return score;
}

////////////////////////////////////////////////////////////////////////

std::unique_ptr<SeepsScore> SeepsClimo::get_seeps_score(int sid, double p_fcst, double p_obs,
                                        int month, int hour) {
   std::unique_ptr<SeepsScore> score;
   auto record = get_record(sid, month, hour);
   const char *method_name = "SeepsClimo::get_seeps_score() -> ";

   if (nullptr != record) {
      score = std::make_unique<SeepsScore>();
      score->p1 = record->p1;
      score->p2 = record->p2;
      score->t1 = record->t1;
      score->t2 = record->t2;
      mlog << Debug(9) << method_name
           << "p1, p2, t1, t2 => "
           << score->p1 << " " << score->p2 << " "
           << score->t1 << " " << score->t2
           << "\n";
      
      score->obs_cat  = seeps_category(p_obs,  record->t1, record->t2);
      score->fcst_cat = seeps_category(p_fcst, record->t1, record->t2);
      score->s_idx = (score->fcst_cat*3)+score->obs_cat;
      score->score = record->scores[score->s_idx];
      mlog << Debug(9) << method_name
           << "obs_cat, fc_cat, s_idx, score => "
           << score->obs_cat << " " << score->fcst_cat
           << " " << score->s_idx << " " << score->score
           << "\n";
   }

   return score;
}

////////////////////////////////////////////////////////////////////////

void SeepsClimo::print_all() {
   cout << "\n";
   cout << "===============  00Z  ===============\n";
   cout << "  sid\tlat\tlon\telv\n";
   cout << "\tmonth\tp1\tp2\tt1\tt2\tscores (3 by 3 matrix)\n";
   for (auto it=seeps_score_00_map.begin();
        it!=seeps_score_00_map.end(); ++it) {
      print_record(it->second.get());
   }

   cout << "\n";
   cout << "===============  12Z  ===============\n";
   cout << "  sid\tlat\tlon\telv\n";
   cout << "\tmonth\tp1\tp2\tt1\tt2\tscores (3 by 3 matrix)\n";
   for (auto it=seeps_score_12_map.begin();
        it!=seeps_score_12_map.end(); ++it) {
      print_record(it->second.get());
   }

}

////////////////////////////////////////////////////////////////////////

void SeepsClimo::print_record(const SeepsClimoRecord *record, bool with_header) const {
   if (with_header) {
      cout << "  sid\tlat\tlon\telv\n";
      cout << "\tmonth\tp1\tp2\tt1\tt2\tscores (3 by 3 matrix)\n";
   }
   cout << "  " << record->sid << "\t" << record->lat << "\t" << record->lon
        << "\t" << record->elv << "\n";
   for (int idx=0; idx<SEEPS_MONTH; idx++) {
      cout << "\t" << (idx+1) << "\t" << record->p1[idx] << "\t" << record->p2[idx]
           << "\t" << record->t1[idx] << "\t" << record->t2[idx];
      for (double month_score : record->scores[idx]) {
         cout << "\t" << month_score;
      }
      cout << "\n";
   }
}

////////////////////////////////////////////////////////////////////////

void SeepsClimo::print_record(const SeepsRecord *record, bool with_header) const {
   if (with_header) cout << "  sid\tlat\tlon\telv\tp1\tp2\tt1\tt2\tscores (3 by 3 matrix)\n";

   cout << "  " << record->sid << "\t" << record->lat << "\t" << record->lon
        << "\t" << record->elv << "\t" << record->p1 << "\t" << record->p2
        << "\t" << record->t1 << "\t" << record->t2;
   for (double matrix_score : record->scores) {
      cout << "\t" << matrix_score;
   }
   cout << " for month " << record->month << "\n";
}

////////////////////////////////////////////////////////////////////////

void SeepsClimo::read_seeps_climo_grid(const ConcatString &filename) {
   clock_t clock_time = clock();
   const char *method_name = "SeepsClimo::read_seeps_climo_grid() -> ";

   try {
      std::array<double,SEEPS_MONTH> p1_00_buf;
      std::array<double,SEEPS_MONTH> p2_00_buf;
      std::array<double,SEEPS_MONTH> t1_00_buf;
      std::array<double,SEEPS_MONTH> t2_00_buf;
      std::array<double,SEEPS_MONTH> p1_12_buf;
      std::array<double,SEEPS_MONTH> p2_12_buf;
      std::array<double,SEEPS_MONTH> t1_12_buf;
      std::array<double,SEEPS_MONTH> t2_12_buf;
      std::array<double,SEEPS_MONTH*SEEPS_MATRIX_SIZE> matrix_00_buf;
      std::array<double,SEEPS_MONTH*SEEPS_MATRIX_SIZE> matrix_12_buf;
      std::unique_ptr<netCDF::NcFile> nc_file = open_ncfile(filename.c_str());
      SeepsClimo::clear();

      // dimensions: month = 12 ; nstn = 5293 ; nmatrix = 9 ;
      get_dim(nc_file.get(), dim_name_nstn, nstn, true);
      mlog << Debug(6) << method_name
           << "dimensions nstn = " << nstn << "\n";
      if (standalone_debug_seeps) {
         cout << method_name
              << "dimensions nstn = " << nstn << "\n";
      }

      vector<int>    sid_array(nstn);
      vector<double> lat_array(nstn);
      vector<double> lon_array(nstn);
      vector<double> elv_array(nstn);
      vector<double> p1_00_array(nstn*SEEPS_MONTH);
      vector<double> p2_00_array(nstn*SEEPS_MONTH);
      vector<double> t1_00_array(nstn*SEEPS_MONTH);
      vector<double> t2_00_array(nstn*SEEPS_MONTH);
      vector<double> p1_12_array(nstn*SEEPS_MONTH);
      vector<double> p2_12_array(nstn*SEEPS_MONTH);
      vector<double> t1_12_array(nstn*SEEPS_MONTH);
      vector<double> t2_12_array(nstn*SEEPS_MONTH);
      vector<double> matrix_00_array(nstn*SEEPS_MONTH*SEEPS_MATRIX_SIZE);
      vector<double> matrix_12_array(nstn*SEEPS_MONTH*SEEPS_MATRIX_SIZE);

      NcVar var_sid       = get_nc_var(nc_file.get(), var_name_sid);
      NcVar var_lat       = get_nc_var(nc_file.get(), var_name_lat);
      NcVar var_lon       = get_nc_var(nc_file.get(), var_name_lon);
      NcVar var_elv       = get_nc_var(nc_file.get(), var_name_elv);
      NcVar var_p1_00     = get_nc_var(nc_file.get(), var_name_p1_00);
      NcVar var_p2_00     = get_nc_var(nc_file.get(), var_name_p2_00);
      NcVar var_t1_00     = get_nc_var(nc_file.get(), var_name_t1_00);
      NcVar var_t2_00     = get_nc_var(nc_file.get(), var_name_t2_00);
      NcVar var_p1_12     = get_nc_var(nc_file.get(), var_name_p1_12);
      NcVar var_p2_12     = get_nc_var(nc_file.get(), var_name_p2_12);
      NcVar var_t1_12     = get_nc_var(nc_file.get(), var_name_t1_12);
      NcVar var_t2_12     = get_nc_var(nc_file.get(), var_name_t2_12);
      NcVar var_matrix_00 = get_nc_var(nc_file.get(), var_name_matrix_00);
      NcVar var_matrix_12 = get_nc_var(nc_file.get(), var_name_matrix_12);

      if (IS_INVALID_NC(var_sid) || !get_nc_data(&var_sid, sid_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get sid\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_lat) || !get_nc_data(&var_lat, lat_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get lat\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_lon) || !get_nc_data(&var_lon, lon_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get lon\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_elv) || !get_nc_data(&var_elv, elv_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get elv\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_p1_00) || !get_nc_data(&var_p1_00, p1_00_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get p1_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_p2_00) || !get_nc_data(&var_p2_00, p2_00_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get p2_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_t1_00) || !get_nc_data(&var_t1_00, t1_00_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get t1_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_t2_00) || !get_nc_data(&var_t2_00, t2_00_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get t2_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_p1_12) || !get_nc_data(&var_p1_12, p1_12_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get p1_12\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_p2_12) || !get_nc_data(&var_p2_12, p2_12_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get p2_12\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_t1_12) || !get_nc_data(&var_t1_12, t1_12_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get t1_12\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_t2_12) || !get_nc_data(&var_t2_12, t2_12_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get t2_12\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_matrix_00) || !get_nc_data(&var_matrix_00, matrix_00_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get matrix_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_matrix_12) || !get_nc_data(&var_matrix_12, matrix_12_array.data())) {
         mlog << Error << "\n" << method_name
              << "Did not get matrix_12\n\n";
         exit(1);
      }

      std::unique_ptr<SeepsClimoRecord> rec_00;
      std::unique_ptr<SeepsClimoRecord> rec_12;
      for (int idx=0; idx<nstn; idx++) {
         int sid = sid_array[idx];
         int start_offset = idx * SEEPS_MONTH;
         for (int idx2=0; idx2<SEEPS_MONTH; idx2++) {
            p1_00_buf[idx2] = p1_00_array[start_offset + idx2];
            p2_00_buf[idx2] = p2_00_array[start_offset + idx2];
            t1_00_buf[idx2] = t1_00_array[start_offset + idx2];
            t2_00_buf[idx2] = t2_00_array[start_offset + idx2];
            p1_12_buf[idx2] = p1_12_array[start_offset + idx2];
            p2_12_buf[idx2] = p2_12_array[start_offset + idx2];
            t1_12_buf[idx2] = t1_12_array[start_offset + idx2];
            t2_12_buf[idx2] = t2_12_array[start_offset + idx2];
            int offset_to = idx2 * SEEPS_MATRIX_SIZE;
            int offset_from = (start_offset + idx2) * SEEPS_MATRIX_SIZE;
            for (int idx3=0; idx3<SEEPS_MATRIX_SIZE; idx3++) {
               matrix_00_buf[offset_to+idx3] = matrix_00_array[offset_from+idx3];
               matrix_12_buf[offset_to+idx3] = matrix_12_array[offset_from+idx3];
            }
         }
         rec_00 = create_climo_record(sid, lat_array[idx], lon_array[idx], elv_array[idx],
                                      {p1_00_buf.data(), p2_00_buf.data(), t1_00_buf.data(),
                                       t2_00_buf.data(), matrix_00_buf.data()});
         rec_12 = create_climo_record(sid, lat_array[idx], lon_array[idx], elv_array[idx],
                                      {p1_12_buf.data(), p2_12_buf.data(), t1_12_buf.data(),
                                       t2_12_buf.data(), matrix_12_buf.data()});
         seeps_score_00_map[sid] = std::move(rec_00);
         seeps_score_12_map[sid] = std::move(rec_12);
      }

      nc_file.reset();

      float duration = (float)(clock() - clock_time)/CLOCKS_PER_SEC;
      mlog << Debug(6) << method_name
           << "took " << duration << " seconds\n";
      if (standalone_debug_seeps) {
         cout << method_name
              << "took " << duration  << " seconds\n";
      }
   }
   catch(int i_err) {

      set_seeps_ready(false);
      mlog << Error << "\n" << method_name
           << "encountered an error on reading " << filename << ". ecception_code="  << i_err << "\n\n";

      exit(i_err);
   } // end catch block

}

////////////////////////////////////////////////////////////////////////

SeepsClimoGrid::SeepsClimoGrid(int month, const ConcatString &seeps_climo_name)
   : SeepsClimoBase{seeps_climo_name}, month{month}
{
   SeepsClimoGrid::clear();

   ConcatString seeps_name = get_climo_filename(SeepsClimoGrid::get_env_climo_name(),
                                                SeepsClimoGrid::get_def_climo_name());
   if (file_exists(seeps_name.c_str())) SeepsClimoGrid::read_seeps_climo_grid(seeps_name);
}

////////////////////////////////////////////////////////////////////////

SeepsClimoGrid::~SeepsClimoGrid() {
   SeepsClimoGrid::clear();
}

////////////////////////////////////////////////////////////////////////

void SeepsClimoGrid::init_from_scratch() {
   clear();
}

////////////////////////////////////////////////////////////////////////

void SeepsClimoGrid::clear() {

   SeepsClimoBase::clear();

   p1_buf.clear();
   p2_buf.clear();
   t1_buf.clear();
   t2_buf.clear();
   s_odfl_buf.clear();
   s_odfh_buf.clear();
   s_olfd_buf.clear();
   s_olfh_buf.clear();
   s_ohfd_buf.clear();
   s_ohfl_buf.clear();
};

////////////////////////////////////////////////////////////////////////

std::unique_ptr<SeepsScore> SeepsClimoGrid::get_record(int ix, int iy,
                                       double p_fcst, double p_obs) {
   std::unique_ptr<SeepsScore> seeps_record;
   const char *method_name = "SeepsClimoGrid::get_record() -> ";

   if (!is_bad_data(p_fcst) && !is_bad_data(p_obs)) {
      int offset = iy * nx + ix;
      double p1 = p1_buf[offset];
      double t1 = t1_buf[offset];
      double t2 = t2_buf[offset];

      // MET #3642: Skip grid points with missing climatology values
      if (is_bad_data(p1) || is_bad_data(t1) || is_bad_data(t2)) {
         mlog << Debug(7) << method_name
              << "skipped for missing climatology p1=" << p1
              << ", t1=" << t1 << ", t2=" << t2 << "\n";
      }
      else if (check_seeps_p1_thresh(p1)) {
         // Determine location in contingency table
         int ic = seeps_category(p_obs,  t1, t2);
         int jc = seeps_category(p_fcst, t1, t2);
         double score = get_seeps_score(offset, ic, jc);

         seeps_record = std::make_unique<SeepsScore>();
         seeps_record->obs_cat = ic;
         seeps_record->fcst_cat = jc;
         seeps_record->s_idx = (jc*3)+ic;
         seeps_record->p1 = p1;
         seeps_record->p2 = p2_buf[offset];
         seeps_record->t1 = t1;
         seeps_record->t2 = t2;
         seeps_record->score = score;
      }
      else {
         increase_filtered_count();
         mlog << Debug(7) << method_name
              << " filtered by threshold p1="
              << p1_buf[offset] << "\n";
      }
   }

   return seeps_record;
}

////////////////////////////////////////////////////////////////////////

double SeepsClimoGrid::get_seeps_score(int offset, int obs_cat, int fcst_cat) {
   double score = bad_data_double;
   const char *method_name = "SeepsClimoGrid::get_seeps_score() -> ";

   if (offset < 0 || offset >= (nx * ny)) {
      mlog << Error << method_name
           << "offset (" << offset << ") is too big ("
           << (nx*ny) << ")\n";
      return score;
   }

   // Place climate score depending on obs and forecast categories
   if (obs_cat == 0) {
      if (fcst_cat == 1) score = s_odfl_buf[offset];
      else if (fcst_cat == 2) score = s_odfh_buf[offset];
      else score = 0.;
   }
   else if (obs_cat == 1) {
      if (fcst_cat == 0) score = s_olfd_buf[offset];
      else if (fcst_cat == 2) score = s_olfh_buf[offset];
      else score = 0.;
   }
   else {
      if (fcst_cat == 0) score = s_ohfd_buf[offset];
      else if (fcst_cat == 1) score = s_ohfl_buf[offset];
      else score = 0.;
   }
   mlog << Debug(9) << method_name
        << "obs_cat = " << obs_cat
        << ", fcst_cat = " << fcst_cat
        << ", score = " << score << "\n";

   return score;
}

////////////////////////////////////////////////////////////////////////

void SeepsClimoGrid::read_seeps_climo_grid(const ConcatString &filename) {
   clock_t clock_time = clock();
   const char *method_name = "SeepsClimoGrid::read_seeps_climo_grid() -> ";

   try {
      std::unique_ptr<netCDF::NcFile> nc_file = open_ncfile(filename.c_str());

      // Require the latitude and longitude dimensions
      if (!has_dim(nc_file.get(), dim_name_lat) || !has_dim(nc_file.get(), dim_name_lon)) {
         mlog << Error << "\n" << method_name
              << "\"" << filename << "\" is not valid SEEPS climo file\n\n";
         exit(1);
      }

      get_dim(nc_file.get(), dim_name_lat, ny, true);
      get_dim(nc_file.get(), dim_name_lon, nx, true);
      mlog << Debug(6) << method_name
           << "dimensions lon = " << nx << " lat = " << ny
           << " month=" << month << "\n";
      if (standalone_debug_seeps) {
         cout << method_name
              << "dimensions lon = " << nx << " lat = " << ny
              << " month=" << month << "\n";
      }

      // Variables in climo file named as s_odfl, s_odfh etc. These then stored
      // into new convention s_odfl, s_odfh etc.

      p1_buf.resize(nx*ny);
      p2_buf.resize(nx*ny);
      t1_buf.resize(nx*ny);
      t2_buf.resize(nx*ny);
      s_odfl_buf.resize(nx*ny);
      s_odfh_buf.resize(nx*ny);
      s_olfd_buf.resize(nx*ny);
      s_olfh_buf.resize(nx*ny);
      s_ohfd_buf.resize(nx*ny);
      s_ohfl_buf.resize(nx*ny);

      LongArray curs;
      LongArray dims;
      NcVar var_p1_00  = get_nc_var(nc_file.get(), var_name_p1_00);
      NcVar var_p2_00  = get_nc_var(nc_file.get(), var_name_p2_00);
      NcVar var_t1_00  = get_nc_var(nc_file.get(), var_name_t1_00);
      NcVar var_t2_00  = get_nc_var(nc_file.get(), var_name_t2_00);
      NcVar var_odfl_00 = get_nc_var(nc_file.get(), var_name_odfl_00);
      NcVar var_odfh_00 = get_nc_var(nc_file.get(), var_name_odfh_00);
      NcVar var_olfd_00 = get_nc_var(nc_file.get(), var_name_olfd_00);
      NcVar var_olfh_00 = get_nc_var(nc_file.get(), var_name_olfh_00);
      NcVar var_ohfd_00 = get_nc_var(nc_file.get(), var_name_ohfd_00);
      NcVar var_ohfl_00 = get_nc_var(nc_file.get(), var_name_ohfl_00);

      curs.add(month-1);
      curs.add(0);
      curs.add(0);
      dims.add(1);
      dims.add(ny);
      dims.add(nx);

      if (IS_INVALID_NC(var_p1_00) || !get_nc_data(&var_p1_00, p1_buf.data(), dims, curs)) {
         mlog << Error << "\n" << method_name
              << "Did not get p1_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_p2_00) || !get_nc_data(&var_p2_00, p2_buf.data(), dims, curs)) {
         mlog << Error << "\n" << method_name
              << "Did not get p2_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_t1_00) || !get_nc_data(&var_t1_00, t1_buf.data(), dims, curs)) {
         mlog << Error << "\n" << method_name
              << "Did not get t1_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_t2_00) || !get_nc_data(&var_t2_00, t2_buf.data(), dims, curs)) {
         mlog << Error << "\n" << method_name
              << "Did not get t2_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_odfl_00) || !get_nc_data(&var_odfl_00, s_odfl_buf.data(), dims, curs)) {
         mlog << Error << "\n" << method_name
              << "Did not get odfl_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_odfh_00) || !get_nc_data(&var_odfh_00, s_odfh_buf.data(), dims, curs)) {
         mlog << Error << "\n" << method_name
              << "Did not get odfh_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_olfd_00) || !get_nc_data(&var_olfd_00, s_olfd_buf.data(), dims, curs)) {
         mlog << Error << "\n" << method_name
              << "Did not get olfd_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_olfh_00) || !get_nc_data(&var_olfh_00, s_olfh_buf.data(), dims, curs)) {
         mlog << Error << "\n" << method_name
              << "Did not get olfh_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_ohfd_00) || !get_nc_data(&var_ohfd_00, s_ohfd_buf.data(), dims, curs)) {
         mlog << Error << "\n" << method_name
              << "Did not get ohfd_00\n\n";
         exit(1);
      }
      if (IS_INVALID_NC(var_ohfl_00) || !get_nc_data(&var_ohfl_00, s_ohfl_buf.data(), dims, curs)) {
         mlog << Error << "\n" << method_name
              << "Did not get ohfl_00\n\n";
         exit(1);
      }
      nc_file.reset();

      for(int i = 0; i < ny+3; i++) {
        mlog << Debug(9) << method_name
             << "s_odfl_buf[" << i << "] = " << s_odfl_buf[i] << "\n";
      }

      float duration = (float)(clock() - clock_time)/CLOCKS_PER_SEC;
      mlog << Debug(6) << method_name
           << "took " << duration << " seconds\n";
      if (standalone_debug_seeps) {
         cout << method_name
              << "took " << duration  << " seconds\n";
      }
   }
   catch(...) {

      set_seeps_ready(false);
      mlog << Error << "\n" << method_name
           << "encountered an error on reading " << filename << ".\n\n";
      exit(-1);

   } // end catch block

}


////////////////////////////////////////////////////////////////////////

void SeepsClimoGrid::print_all() {
   const char *method_name = "SeepsClimoGrid::print_all() -> ";
   if (standalone_debug_seeps) {
      int offset;
      offset = 0;
      cout << method_name << " p1_buf[" << offset << "] = " <<  p1_buf[offset]  << "\n";
      cout << method_name << " p2_buf[" << offset << "] = " <<  p2_buf[offset]  << "\n";
      cout << method_name << " t1_buf[" << offset << "] = " <<  t1_buf[offset]  << "\n";
      cout << method_name << " t2_buf[" << offset << "] = " <<  t2_buf[offset]  << "\n";
      cout << method_name << "s_odfl_buf[" << offset << "] = " << s_odfl_buf[offset]  << "\n";
      cout << method_name << "s_odfh_buf[" << offset << "] = " << s_odfh_buf[offset]  << "\n";
      cout << method_name << "s_olfd_buf[" << offset << "] = " << s_olfd_buf[offset]  << "\n";
      cout << method_name << "s_olfh_buf[" << offset << "] = " << s_olfh_buf[offset]  << "\n";
      cout << method_name << "s_ohfd_buf[" << offset << "] = " << s_ohfd_buf[offset]  << "\n";
      cout << method_name << "s_ohfl_buf[" << offset << "] = " << s_ohfl_buf[offset]  << "\n";
      
      offset = (nx*ny) - 1;
      cout << method_name << " p1_buf[" << offset << "] = " <<  p1_buf[offset]  << "\n";
      cout << method_name << " p2_buf[" << offset << "] = " <<  p2_buf[offset]  << "\n";
      cout << method_name << " t1_buf[" << offset << "] = " <<  t1_buf[offset]  << "\n";
      cout << method_name << " t2_buf[" << offset << "] = " <<  t2_buf[offset]  << "\n";
      cout << method_name << "s_odfl_buf[" << offset << "] = " << s_odfl_buf[offset]  << "\n";
      cout << method_name << "s_odfh_buf[" << offset << "] = " << s_odfh_buf[offset]  << "\n";
      cout << method_name << "s_olfd_buf[" << offset << "] = " << s_olfd_buf[offset]  << "\n";
      cout << method_name << "s_olfh_buf[" << offset << "] = " << s_olfh_buf[offset]  << "\n";
      cout << method_name << "s_ohfd_buf[" << offset << "] = " << s_ohfd_buf[offset]  << "\n";
      cout << method_name << "s_ohfl_buf[" << offset << "] = " << s_ohfl_buf[offset]  << "\n";
     
   }
}

////////////////////////////////////////////////////////////////////////

