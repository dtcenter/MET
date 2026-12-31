// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*
// ** Copyright UCAR (c) 1992 - 2026
// ** University Corporation for Atmospheric Research (UCAR)
// ** National Center for Atmospheric Research (NCAR)
// ** Research Applications Lab (RAL)
// ** P.O.Box 3000, Boulder, Colorado, 80307-3000, USA
// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*


////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <unistd.h>
#include <stdlib.h>
#include <cmath>

#include <netcdf>

#include "data2d_ugrid.h"
#include "vx_math.h"
#include "vx_log.h"

using namespace std;
using namespace netCDF;

////////////////////////////////////////////////////////////////////////

static const int error_code_no_error                = 0;
static const int error_code_no_time_dim             = 1;
static const int error_code_missing_time_value      = 2;
static const int error_code_missing_time_values     = 3;
static const int error_code_missing_time_offsets    = 4;
static const int error_code_empty_times             = 5;
static const int error_code_bad_increment           = 6;
static const int error_code_bad_offset              = 7;
static const int error_code_unknown                 = 999;

////////////////////////////////////////////////////////////////////////
//
// Code for class MetUGridDataFile
//
////////////////////////////////////////////////////////////////////////

MetUGridDataFile::MetUGridDataFile() {

   ugrid_init_from_scratch();

}

////////////////////////////////////////////////////////////////////////

MetUGridDataFile::~MetUGridDataFile() {

   MetUGridDataFile::close();
}

////////////////////////////////////////////////////////////////////////

MetUGridDataFile::MetUGridDataFile(const MetUGridDataFile &) {

   mlog << Error << "\nMetUGridDataFile::MetUGridDataFile(const MetUGridDataFile &) -> "
        << "should never be called!\n\n";
   exit(1);
}

////////////////////////////////////////////////////////////////////////

MetUGridDataFile & MetUGridDataFile::operator=(const MetUGridDataFile &) {

   mlog << Error << "\nMetUGridDataFile::operator=(const MetUGridDataFile &) -> "
        << "should never be called!\n\n";
   exit(1);
}

////////////////////////////////////////////////////////////////////////

bool MetUGridDataFile::fail_with_error(const char *method_name, const std::string &msg) {
   mlog << Error << std::string("\n") << method_name << msg << "\n\n";
   close();
   return false;
}

////////////////////////////////////////////////////////////////////////

void MetUGridDataFile::ugrid_init_from_scratch() {

   _file.reset();
   _cur_time_index = -1;
   _cur_vert_index = -1;

   MetUGridDataFile::close();

   return;
}

////////////////////////////////////////////////////////////////////////

void MetUGridDataFile::close() {

   _file.reset();

   return;
}

////////////////////////////////////////////////////////////////////////

bool MetUGridDataFile::open(const char * _filename) {
   const char *method_name = "MetUGridDataFile::open(const char *) -> ";

   close();

   _file = std::make_unique<UGridFile>();

   if(!_file->open(_filename)) {
      return fail_with_error(method_name, std::string("unable to open NetCDF file \"") + _filename + "\"");
   }

   Filename = _filename;

   return true;
}

////////////////////////////////////////////////////////////////////////

bool MetUGridDataFile::open_metadata(const char * _filename) {
   const char *method_name = "MetUGridDataFile::open_metadata(const char *) -> ";

   if (! _file) {
      return fail_with_error(method_name, std::string("UGridFile is not initiated to handle \"") + _filename + "\"");
   }

   if (!_file->open_metadata(_filename)) {
      if (!file_exists(_filename)) {
         return fail_with_error(method_name, std::string("the UGRID coordinates file \"")
                                + _filename + "\" does not exist.");
      }
      return fail_with_error(method_name, std::string("unable to read the UGRID coordinates file \"")
                             + _filename + "\" as NetCDF.");
   }

   meta_filename = _filename;

   Raw_Grid = std::make_unique<Grid>();

   (*Raw_Grid) = _file->grid;

   Dest_Grid = std::make_unique<Grid>();

   (*Dest_Grid) = (*Raw_Grid);

   return true;
}

////////////////////////////////////////////////////////////////////////

void MetUGridDataFile::dump(ostream & out, int depth) const {

   if(_file) _file->dump(out, depth);

   return;
}

////////////////////////////////////////////////////////////////////////

bool MetUGridDataFile::data_plane(VarInfo &vinfo, DataPlane &plane,
                                  bool do_winds) {
   bool status = false;
   auto data_var = (NcVarInfo *)nullptr;
   static const string method_name
      = "MetUGridDataFile::data_plane(VarInfo &, DataPlane &, bool) -> ";

   // Initialize the data plane

   plane.clear();

   ConcatString req_name = vinfo.req_name();
   data_var = _file->find_by_name(req_name.c_str());
   if (nullptr != data_var) {

      // Read the data
      status = data_plane(vinfo, plane, data_var, do_winds);

      // Assume that UGRID winds are earth-relative
      vinfo.set_grid_relative_flag(false);

      // Attempt to derive the data
      if(!status && do_winds) {
         status = derive_winds(&vinfo, plane);

         // Process the derived data plane
         if(status) status = process_data_plane(&vinfo, plane);
      }
   }
   else {
      LevelInfo level = vinfo.level();
      long lvl_lower = level.lower();
      long lvl_upper = level.upper();
      vector<NcVarInfo *> vinfo_list;
      if (_file->find_nc_vinfo_list(req_name.c_str(), vinfo_list)) {

         for (const NcVarInfo *nc_var_info : vinfo_list) {
            int vlevel = extract_vlevels(req_name, nc_var_info->name.c_str());
            if (vlevel >= lvl_lower && vlevel <= lvl_upper) {
               vinfo.set_req_name(nc_var_info->name.c_str());
               status = data_plane(vinfo, plane, nc_var_info, do_winds);
               if (status) {
                  mlog << Debug(5) << method_name
                       << "Found range match for VarInfo \"" << req_name
                       << " (" << nc_var_info->name << ")\"\n";
                  break;
               }
            }
         }
         vinfo.set_name(req_name.c_str());  // restore the name
      }
   }

   return status;
}


////////////////////////////////////////////////////////////////////////
// Find the actual variable from the requested variuable name.
// The requested variable name is the prefix of the actual variable name.
//

bool MetUGridDataFile::data_plane(VarInfo &vinfo, DataPlane &plane,
                                  const NcVarInfo *data_var, bool do_winds)
{
   // Not sure why we do this
   bool status = false;
   const long time_cnt = (long)_file->ValidTime.n();
   VarInfoUGrid *vinfo_nc = (VarInfoUGrid *)&vinfo;
   static const string method_name_s = "MetUGridDataFile::data_plane() -> ";
   static const string method_name
         = "MetUGridDataFile::data_plane(VarInfo &, DataPlane &, const NcVarInfo *, bool) -> ";

   // Initialize the data plane

   plane.clear();

   NumArray dim_value = vinfo_nc->dim_value();
   LongArray dimension(vinfo_nc->dimension());
   BoolArray is_offset(vinfo_nc->is_offset());

   if (nullptr != data_var) {
      int zdim_slot = data_var->z_slot;
      int time_dim_slot = data_var->t_slot;

      // Only the parenthesized level notation selects the vertical dimension,
      // either by index or by value. A range, from data_plane_array(), sets it too.
      int dim_size = dimension.n_elements();
      bool level_selects_z =
            (vinfo.magic_str().find('(') >= 0) &&
            (zdim_slot >= 0) && (zdim_slot < dim_size) &&
            (dimension[zdim_slot] != vx_data2d_star);
      check_vert_level_selected(vinfo, data_var,
                                (level_selects_z || _cur_vert_index >= 0),
                                method_name_s);

      // Adjust dimension and is_offset
      if (0 == dim_size) {
         for (int idx=0; idx<data_var->Ndims; idx++) {
            long offset = 0;
            if (zdim_slot == idx &&_cur_vert_index >= 0) offset = _cur_vert_index;
            else if (time_dim_slot != idx) offset = vx_data2d_star;
            dimension.add(offset);
            is_offset.add(true);
         }
      }
      else if (dim_size < data_var->Ndims) {
         for (int idx=dim_size; idx<data_var->Ndims; idx++) {
            long offset = 0;
            if (zdim_slot == idx &&_cur_vert_index >= 0) offset = _cur_vert_index;
            else if (time_dim_slot != idx) offset = vx_data2d_star;
            dimension.add(offset);
            is_offset.add(true);
         }
      }
      for (int idx=0; idx<is_offset.n(); idx++) {
         long dim_offset = dimension[idx];
         if (dim_offset == vx_data2d_star) {
            if (idx == time_dim_slot || idx == zdim_slot) dimension[idx] = 0;  // force offset to 0
            continue;
         }
         if (idx == time_dim_slot) {
            long time_offset = dim_offset;
            if (time_offset == range_flag) time_offset = _cur_time_index;   // from data_plane_array()
            else if (!is_offset[idx]) {
               time_offset = get_time_offset(dim_value[idx], time_cnt,
                                             vinfo.req_name().c_str(), method_name);
            }
            else if ((0 > time_offset) || (time_offset >= time_cnt)) {
               time_offset = convert_time_to_offset(time_offset);
            }
            if ((0 > time_offset) || (time_offset >= time_cnt)) {
               mlog << Error << "\n" << method_name << "the requested time offset "
                    << time_offset << " for \"" << vinfo.req_name() << "\" variable "
                    << "is out of range (between 0 and " << (time_cnt-1) << ").\n\n";
               return false;
            }
            dimension[time_dim_slot] = time_offset;
         }
         else if (idx == zdim_slot) {
            auto z_cnt = (long)get_dim_size(_file->get_vert_dim());
            long z_offset = dim_offset;
            if (z_offset == range_flag) z_offset = _cur_vert_index;   // from data_plane_array()
            else if (!is_offset[idx]) {
               // convert the value to index for slicing
               z_offset = get_vertical_offset(dim_value[idx]);
               if (z_offset < 0) {
                  mlog << Error << "\n" <<  method_name_s
                       << "the vertical level value (" << dim_value[idx]
                       << ") does not exist at the " << _file->z_var_name << " variable\n\n";
                  exit(1);
               }
            }
            if ((z_offset >= 0) && (z_offset < z_cnt)) {
              dimension[idx] = long(z_offset);
            }
         }
      }

      // Read the data
      status = read_data_plane(data_var->name, vinfo, plane, dimension, do_winds);
   }

   return status;
}

////////////////////////////////////////////////////////////////////////

int MetUGridDataFile::data_plane_array(VarInfo &vinfo,
                                       DataPlaneArray &plane_array,
                                       bool do_winds) {
   int n_rec = 0;
   DataPlane plane;
   static const string method_name
         = "MetUGridDataFile::data_plane_array(VarInfo &, DataPlaneArray &) -> ";

   // Initialize
   plane_array.clear();

   LevelInfo level = vinfo.level();
   long lvl_lower = level.lower();
   long lvl_upper = level.upper();
   ConcatString req_name = vinfo.req_name();
   NcVarInfo *data_vinfo = _file->find_by_name(req_name.c_str());
   if (level.type() == LevelType_Time) {
      mlog << Error << "\n" << method_name
           << "LevelType_Time for unstructured grid is not enabled\n\n";
      exit(1);
   }
   else if (level.type() == LevelType_Pres) {
      if (nullptr == data_vinfo) {
         vector<NcVarInfo *> vinfo_list;
         if (_file->find_nc_vinfo_list(req_name.c_str(), vinfo_list)) {
            for (const NcVarInfo *nc_var_info : vinfo_list) {
               int vlevel = extract_vlevels(req_name, nc_var_info->name.c_str());
               if (vlevel >= lvl_lower && vlevel <= lvl_upper) {
                  vinfo.set_req_name(nc_var_info->name.c_str());
                  if (data_plane(vinfo, plane, nc_var_info, do_winds)) {
                     plane_array.add(plane, vlevel, vlevel);
                     n_rec++;
                  }
                  mlog << Debug(5) << method_name
                       << "Found range match for VarInfo \"" << req_name
                       << " (" << nc_var_info->name << ")\"\n";
               }
            }
            vinfo.set_name(req_name.c_str());
         }
         else {
            mlog << Error << "\n" << method_name
                 << "Can not find variables which begin with \"" << req_name
                 << "\"\n\n";
            exit(1);
         }
      }
      else {
         // A pressure level does not select a vertical level of a variable
         // found by its exact name. Explain how to request one.
         check_vert_level_selected(vinfo, data_vinfo, false, method_name);
      }
   }
   else {   // if (level.type() == LevelType_None) {
      if (lvl_lower != lvl_upper && nullptr != data_vinfo) {
         int tmp_lower = lvl_lower;
         int tmp_upper = lvl_upper;
         if (data_vinfo->z_slot >= 0) {
            int zdim_size = get_dim_size(data_vinfo->var.get(), data_vinfo->z_slot);
            if (tmp_lower >= zdim_size) tmp_lower = zdim_size - 1;
            if (tmp_upper >= zdim_size) tmp_upper = zdim_size - 1;
         }
         for (int idx=tmp_lower; idx<=tmp_upper; idx++) {
            _cur_vert_index = idx;
            if (data_plane(vinfo, plane, data_vinfo, do_winds)) {
               plane_array.add(plane, lvl_lower, lvl_upper);
               n_rec++;
            }
         }
         _cur_vert_index = -1;   // the range is done
      }
      else if (data_plane(vinfo, plane, do_winds)) {
         plane_array.add(plane, lvl_lower, lvl_upper);
         n_rec++;
      }
   }

   return n_rec;
}

////////////////////////////////////////////////////////////////////////

LongArray MetUGridDataFile::collect_time_offsets(VarInfo &vinfo) const {
   VarInfoUGrid *vinfo_nc = (VarInfoUGrid *)&vinfo;
   static const string method_name
         = "MetUGridDataFile::collect_time_offsets(VarInfo &) -> ";

   LongArray time_offsets;
   const NcVarInfo *info = _file->find_by_name(vinfo_nc->req_name().c_str());

   // Check for variable not found
   if(!info) {
      mlog << Warning << "\n" << method_name
           << "can't find NetCDF variable \"" << vinfo_nc->req_name()
           << "\" in file \"" << Filename << "\".\n\n";
      return time_offsets;
   }

   int time_dim_slot = info->t_slot;
   int time_dim_size = _file->ValidTime.n_elements();
   if (0 < time_dim_size && time_dim_slot < 0) {
      // The time dimension does not exist at the variable and the time
      // variable exists. Stop time slicing and set the time offset to 0.
      time_offsets.add(0);
      return time_offsets;
   }

   double time_lower = bad_data_double;
   double time_upper = bad_data_double;
   int error_code = error_code_no_error;
   LevelInfo level = vinfo.level();
   LongArray dimension = vinfo_nc->dimension();
   bool is_time_range = (level.type() == LevelType_Time);
   bool time_as_value = !level.is_offset();

   long dim_offset = (time_dim_slot >= 0) ? dimension[time_dim_slot] : -1;
   bool include_all_times = (dim_offset == vx_data2d_star);

   int idx;
   TimeArray missing_times;
   if (include_all_times) {
      for (idx=0; idx<time_dim_size; idx++) {
         time_offsets.add(idx);
      }
   }
   else if (is_time_range) {
      double time_inc = level.increment();

      time_lower = level.lower();
      time_upper = level.upper();
      if (time_as_value) {
         int next_offset = -1;
         // Skip times lower than time_lower
         for (idx=0; idx<time_dim_size; idx++) {
            if (_file->ValidTime[idx] < time_lower) continue;
            next_offset = idx;
            if (_file->ValidTime[idx] != time_lower)
               missing_times.add(time_lower);
            else {
               mlog << Debug(9) << method_name << " found the lower time "
                    << unix_to_yyyymmdd_hhmmss(time_lower) << "\n";
               time_offsets.add(idx);
               next_offset++;
            }
            break;
         }

         if (0 > next_offset) error_code = error_code_missing_time_values;
         else if (0 > time_inc) error_code = error_code_bad_increment;
         else if (0 == time_inc) {   // no increment configuration
            for (idx=next_offset; idx<time_dim_size; idx++) {
               if (_file->ValidTime[idx] > time_upper) break;
               time_offsets.add(idx);
               mlog << Debug(9) << method_name << " found the time "
                    << unix_to_yyyymmdd_hhmmss(_file->ValidTime[idx]) << "\n";
            }
         }
         else {
            long next_time;
            next_time = time_lower + time_inc;
            for (idx=next_offset; idx<time_dim_size; idx++) {
               if (_file->ValidTime[idx] > time_upper) break;
               if (_file->ValidTime[idx] < next_time) continue;
               if (_file->ValidTime[idx] == next_time) {
                  time_offsets.add(idx);
                  mlog << Debug(9) << method_name << " found the time "
                       << unix_to_yyyymmdd_hhmmss(_file->ValidTime[idx]) << "\n";
                  next_time += time_inc;
               }
               else { // next_time < _file->ValidTime[idx]
                  while (next_time < _file->ValidTime[idx]) {
                     missing_times.add(next_time);
                     next_time += time_inc;
                  }
                  if (_file->ValidTime[idx] == next_time) {
                     time_offsets.add(idx);
                     mlog << Debug(9) << method_name << " found the time "
                          << unix_to_yyyymmdd_hhmmss(_file->ValidTime[idx]) << "\n";
                     next_time += time_inc;
                  }
               }
               if (next_time > time_upper) break;
            }
         }
      }
      else if (time_lower < time_dim_size) {
         int inc_offset = (time_inc <= 0) ? 1 : time_inc;
         int max_time_offset = time_upper;
         if (max_time_offset == time_dim_size)
            missing_times.add(time_dim_size);
         else if (max_time_offset > time_dim_size) {
            for (idx=time_dim_size; idx<=max_time_offset; idx++)
               missing_times.add(idx);
         }
         for (idx=time_lower; idx<max_time_offset; idx+=inc_offset) {
            time_offsets.add(idx);
            mlog << Debug(9) << method_name << " added index " << idx << "\n";
         }
      }
      
      int missing_count = missing_times.n_elements();
      if (0 < missing_count) {
         for (idx = 0; idx<missing_count; idx++) {
            mlog << Warning << method_name << "Not exist time \""
                 << unix_to_yyyymmdd_hhmmss(missing_times[idx]) << "\".\n";
         }
      }
   }
   else {
      if (time_as_value) dim_offset = convert_time_to_offset(dim_offset);
      if (0 <= time_dim_slot && dim_offset < time_dim_size)
         time_offsets.add(dim_offset);
      else error_code = error_code_unknown;
   }

   int time_count = time_offsets.n_elements();
   if (0 < time_count)
      mlog << Debug(7) << method_name << " Found " << time_count
           << (time_count==1 ? " time" : " times") << " between "
           << unix_to_yyyymmdd_hhmmss(_file->ValidTime[0]) << " and "
           << unix_to_yyyymmdd_hhmmss(_file->ValidTime[time_dim_size-1]) << "\n";
   else {
      mlog << Warning << method_name << "Not found time out of "
           << time_dim_size << ".\n";
      if (include_all_times) error_code = error_code_empty_times;
      else if (is_time_range) {
         error_code = time_as_value ? error_code_missing_time_values
                                    : error_code_missing_time_offsets;
      }
   }
   
   // Handling error code
   if (error_code > error_code_no_error) {
      ConcatString log_msg;
      log_msg << "variable \"" << vinfo_nc->req_name() << "\" ";
      if (error_code == error_code_no_time_dim) {
         log_msg << "does not support the range of times because the time dimension is "
                 << time_dim_size;
      }
      else if (error_code == error_code_missing_time_values) {
         log_msg << "does not have the matching time ranges between "
                 << unix_to_yyyymmdd_hhmmss(time_lower) << " and "
                 << unix_to_yyyymmdd_hhmmss(time_upper);
         if (0 < time_dim_size) {
            log_msg << " from ["
                    << unix_to_yyyymmdd_hhmmss(_file->ValidTime.min()) << " and "
                    << unix_to_yyyymmdd_hhmmss(_file->ValidTime.max()) << "]";
         }
      }
      else if (error_code == error_code_missing_time_offsets) {
         log_msg << "does not have the matching time offsets between "
                 << nint(time_lower) << " and " << nint(time_upper);
         if (0 < time_dim_size) {
            log_msg << " [0 <= offset < " << time_dim_size << "]";
         }
      }
      else if (error_code == error_code_empty_times) {
         log_msg << "does not have the time values";
      }
      else if (error_code == error_code_bad_increment) {
         log_msg << "was configured with bad increment";
      }
      else if (error_code == error_code_bad_offset) {
         log_msg << "was configured with the bad time offset"
                 << " (0 <= offset < " << time_dim_size << ")";
      }
      else if (error_code == error_code_missing_time_value) {
         long time_value = (time_as_value ? dim_offset : -1);
         log_msg << "does not have the matching time "
                 << unix_to_yyyymmdd_hhmmss(time_value) << " ["
                 << unix_to_yyyymmdd_hhmmss(_file->ValidTime.min()) << " and "
                 << unix_to_yyyymmdd_hhmmss(_file->ValidTime.max()) << "]";
      }
      else {
         log_msg.clear();
         log_msg << "variable \"" << vinfo_nc->req_name()
                 << "\" has unknown error (" << error_code << ")";
      }
      mlog << Error << "\n" << method_name << log_msg << ".\n\n";
      exit(1);
   }

   return time_offsets;
}


////////////////////////////////////////////////////////////////////////

long MetUGridDataFile::convert_time_to_offset(double time_value) const {
   bool found = false;
   bool found_value = false;
   long time_offset = bad_data_int;
   int dim_size = _file->ValidTime.n();
   static const string method_name
         = "MetUGridDataFile::convert_time_to_offset() -> ";

   for (int idx=0; idx<dim_size; idx++) {
      if (_file->ValidTime[idx] == time_value) {
         time_offset = idx;
         found = true;
         break;
      }
   }

   if (!found) {
      dim_size = _file->raw_times.n();
      for (int idx=0; idx<dim_size; idx++) {
         if (_file->raw_times[idx] == time_value) {
            time_offset = idx;
            found_value = true;
            break;
         }
      }
   }

   if (found)
      mlog << Debug(7) << method_name << " Found "
           << unix_to_yyyymmdd_hhmmss(time_value)
           << " at index " << time_offset << " from time value\n";
   else if (found_value)
      mlog << Debug(7) << method_name << " Found " << time_value
           << " at index " << time_offset << " from time value\n";
   else
      mlog << Warning << "\n" << method_name << time_value
           << " does not exist at time variable\n\n";

   return time_offset;
}

////////////////////////////////////////////////////////////////////////

/*
long MetUGridDataFile::convert_value_to_offset(double z_value, string z_dim_name) {
   bool found = false;
   long z_offset = bad_data_int;
   int dim_size = _file->vlevels.n();
   static const string method_name
         = "MetUGridDataFile::convert_value_to_offset() -> ";

   for (int idx=0; idx<dim_size; idx++) {
      if (is_eq(_file->vlevels[idx], z_value)) {
         found = true;
         z_offset = idx;
         break;
      }
   }

   if (!found && 0 < z_dim_name.length()) {
      NcVarInfo *var_info = find_var_info_by_dim_name(_file->Var, z_dim_name, _file->Nvars);
      if (var_info) {
         long new_offset = get_index_at_nc_data(var_info->var.get(), z_value, z_dim_name);
         if (new_offset != bad_data_int) z_offset = new_offset;
      }
   }

   return z_offset;
}
*/

////////////////////////////////////////////////////////////////////////

int MetUGridDataFile::extract_vlevels(const ConcatString &var_name_base, const char *var_name) {
   int num_mat = 0;
   StringArray mat;
   int vlevel = bad_data_int;
   ConcatString name_pattern;

   name_pattern.erase();
   name_pattern << "(" << var_name_base << "[ _])([0-9]+)(.*)";
   num_mat = regex_apply(name_pattern.c_str(), 4, var_name, mat);
   if (2 < num_mat) vlevel = atoi(mat[2].c_str());

   return vlevel;
}

////////////////////////////////////////////////////////////////////////


long MetUGridDataFile::get_time_offset(double time_value, const long time_cnt,
                                       const char *var_name, const string &caller) const {
   const long time_threshold_cnt = 10000000;
   long time_offset = convert_time_to_offset(time_value);
   if ((0 > time_offset) || (time_offset >= time_cnt)) {
      if (time_value > time_threshold_cnt)  // from time string (yyyymmdd_hh)
         mlog << Warning << "\n" << caller << "the requested time "
              << unix_to_yyyymmdd_hhmmss(time_value) << " for \""
              << var_name << "\" variable does not exist ("
              << unix_to_yyyymmdd_hhmmss(_file->ValidTime[0]) << " and "
              << unix_to_yyyymmdd_hhmmss(_file->ValidTime[time_cnt-1]) << ").\n\n";
      else
         mlog << Warning << "\n" << caller << "the requested time value "
              << time_value << " for \"" << var_name << "\" variable "
              << "is out of range (between 0 and " << (time_cnt-1) << ").\n\n";
      time_offset = -1;
   }
   return time_offset;
}


////////////////////////////////////////////////////////////////////////

long MetUGridDataFile::get_vertical_offset(double z_value) const {
   long virt_offset = -1;
   for (int idx = 0; idx<_file->vlevels.n(); idx++) {
      if (is_eq(z_value, _file->vlevels[idx])) {
         virt_offset = idx;
         break;
      }
   }
   return virt_offset;
}

////////////////////////////////////////////////////////////////////////
//
// Exit with an error when the requested level does not select one of
// the vertical levels of a variable with a vertical dimension, rather
// than silently reading the first vertical level.
//
////////////////////////////////////////////////////////////////////////

void MetUGridDataFile::check_vert_level_selected(const VarInfo &vinfo,
                                                 const NcVarInfo *data_var,
                                                 bool level_selects_z,
                                                 const std::string &caller) const {

   if (level_selects_z || nullptr == data_var || data_var->z_slot < 0) return;

   int z_slot = data_var->z_slot;
   int z_cnt = get_dim_size(data_var->var.get(), z_slot);
   if (z_cnt <= 1) return;

   // Build the level notation
   ConcatString idx_str;
   ConcatString val_str;
   for (int idx=0; idx<data_var->Ndims; idx++) {
      const char *sep = (idx > 0 ? "," : "");
      if (idx == z_slot) {
         idx_str << sep << "k";
         val_str << sep << "@value";
      }
      else if (idx == data_var->t_slot) {
         idx_str << sep << "0";
         val_str << sep << "0";
      }
      else {
         idx_str << sep << "*";
         val_str << sep << "*";
      }
   }

   ConcatString msg;
   msg << "the requested field \"" << vinfo.magic_str()
       << "\" does not select one of the " << z_cnt
       << " vertical levels of \"" << data_var->name
       << "\" (dimension \"" << data_var->var->getDim(z_slot).getName().c_str()
       << "\"). Request the vertical index k as level = \"(" << idx_str << ")\"";

   // The value notation needs a vertical coordinate variable
   if (_file->z_var_name.nonempty() && _file->vlevels.n() > 0) {
      msg << " or the vertical coordinate value as level = \"("
          << val_str << ")\"";
   }

   mlog << Error << "\n" << caller << msg << ".\n\n";
   exit(1);
}

////////////////////////////////////////////////////////////////////////

int MetUGridDataFile::index(VarInfo &vinfo){

   if( nullptr == _file->find_by_name( vinfo.name().c_str() ) ) return -1;

   if( ( vinfo.valid() != 0         && _file->ValidTime[0] != vinfo.valid() ) ||
       ( vinfo.init()  != 0         && _file->InitTime     != vinfo.init()  ) ||
       ( !is_bad_data(vinfo.lead()) && _file->lead_time()  != vinfo.lead()  ) )
      return -1;

   return 0;
}

////////////////////////////////////////////////////////////////////////

bool MetUGridDataFile::read_data_plane(ConcatString var_name, VarInfo &vinfo,
                                       DataPlane &plane, const LongArray &dimension,
                                       bool do_winds) {
   static const string method_name = "MetUGridDataFile::read_data_plane() -> ";

   // Read the data
   auto info = (NcVarInfo *) nullptr;

   bool status = _file->getData(var_name.c_str(),
                                dimension,
                                plane, info);

   // Check that the times match those requested

   if (status)
   {
      // Check that the valid time matches the request

      if (vinfo.valid() > 0 && vinfo.valid() != plane.valid())
      {
         // Compute time strings

         ConcatString req_time_str  = unix_to_yyyymmdd_hhmmss(vinfo.valid());
         ConcatString data_time_str = unix_to_yyyymmdd_hhmmss(plane.valid());

         mlog << Warning << "\n" << method_name
              << "for \"" << vinfo.req_name() << "\" variable, the valid "
              << "time does not match the requested valid time: ("
              << data_time_str << " != " << req_time_str << ")\n\n";
         status = false;
      }

      // Check that the lead time matches the request

      if (vinfo.lead() > 0 && vinfo.lead() != plane.lead())
      {
         // Compute time strings

         ConcatString req_time_str  = sec_to_hhmmss(vinfo.lead());
         ConcatString data_time_str = sec_to_hhmmss(plane.lead());

         mlog << Warning << "\n" << method_name
              << "for \"" << vinfo.req_name() << "\" variable, the lead "
              << "time does not match the requested lead time: ("
              << data_time_str << " != " << req_time_str << ")\n\n";
         status = false;
      }

      // Handle wind rotation
      if(status && do_winds) status = rotate_winds(&vinfo, plane);

      if (status) status = process_data_plane(&vinfo, plane);

      // Set the VarInfo object's name, long_name, level, and units strings

      if (!info->name_att.empty())
         vinfo.set_name(info->name_att);
      else
         vinfo.set_name(info->name);

      if (!info->long_name_att.empty())
         vinfo.set_long_name(info->long_name_att.c_str());

      if (!info->level_att.empty())
         vinfo.set_level_name(info->level_att.c_str());

      if (!info->units_att.empty())
         vinfo.set_units(info->units_att.c_str());
   }

   return status;
}

////////////////////////////////////////////////////////////////////////

void MetUGridDataFile::set_ugrid_configs(const ConcatString &dataset_name,
                                         double max_distance_km,
                                         const ConcatString &map_config_filename) {
   _file->set_dataset(dataset_name);
   if (!map_config_filename.empty()) {
      _file->set_map_config_file(map_config_filename);
   }
   if (!is_eq(bad_data_double, max_distance_km)) {
      _file->set_max_distance_km(max_distance_km);
   }
}


////////////////////////////////////////////////////////////////////////
