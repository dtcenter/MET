#include <memory>
// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*
// ** Copyright UCAR (c) 1992 - 2026
// ** University Corporation for Atmospheric Research (UCAR)
// ** National Center for Atmospheric Research (NCAR)
// ** Research Applications Lab (RAL)
// ** P.O.Box 3000, Boulder, Colorado, 80307-3000, USA
// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*


////////////////////////////////////////////////////////////////////////


#ifndef  __MET_VX_DATA_2D_UGRID_H__
#define  __MET_VX_DATA_2D_UGRID_H__


////////////////////////////////////////////////////////////////////////


#include "data_plane.h"
#include "data_class.h"
#include "var_info_ugrid.h"
#include "ugrid_file.h"
#include "two_to_one.h"


////////////////////////////////////////////////////////////////////////


class MetUGridDataFile : public Met2dDataFile {

   private:

      void ugrid_init_from_scratch();
      long convert_time_to_offset(double time_value) const;
      LongArray collect_time_offsets(VarInfo &vinfo) const;
      bool fail_with_error(const char *method_name, const std::string &msg);
      long get_time_offset(double time_value, const long time_cnt,
                           const char *var_name, const std::string &caller) const;
      long get_vertical_offset(double z_value) const;
      void check_vert_level_selected(const VarInfo &vinfo, const NcVarInfo *data_var,
                                     bool level_selects_z, const std::string &caller) const;

      MetUGridDataFile(const MetUGridDataFile &);
      MetUGridDataFile & operator=(const MetUGridDataFile &);

      //
      //  NetCDF file
      //
      
      std::unique_ptr<UGridFile> _file;
      long _cur_time_index; // current time index to get the data plane (for array of data_plane)
      long _cur_vert_index; // current vertical index to get the data plane (for array of data_plane)

   protected:

      ConcatString meta_filename;

   public:

      MetUGridDataFile();
     ~MetUGridDataFile();

      int nx() const override
      {
         if (_file == nullptr)
            return 0;
    
         return _file->getNx();
      }
      

      int ny() const override
      {
         return 1;
      }
      

      //
      //  set stuff
      //

      //
      //  get stuff
      //

      GrdFileType file_type() const override;

      //  retrieve the first matching data plane

      bool data_plane(VarInfo &, DataPlane &, bool do_winds = true) override;
      bool data_plane(VarInfo &, DataPlane &, const NcVarInfo *, bool do_winds);

      //  retrieve all matching data planes

      int data_plane_array(VarInfo &, DataPlaneArray &, bool do_winds = true) override;

      //  retrieve the index of the first matching record

      int extract_vlevels(const ConcatString &var_name_base, const char *var_name);

      int index(VarInfo &) override;

      bool read_data_plane(ConcatString var_name, VarInfo &vinfo,
                           DataPlane &plane, const LongArray &dimension,
                           bool do_winds);

      //
      //  do stuff
      //

      bool open  (const char * filename) override;
      bool open_metadata(const char * filename);
      ConcatString coordinate_file() const;
      void set_ugrid_configs(const ConcatString &dataset_name, double max_distance_km,
                             const ConcatString &map_config_filename);

      void close () override;

      void dump(std::ostream &, int = 0) const override;

};


////////////////////////////////////////////////////////////////////////


inline GrdFileType  MetUGridDataFile::file_type()       const { return FileType_UGrid;         }
inline ConcatString MetUGridDataFile::coordinate_file() const { return _file->coordinate_nc(); }


////////////////////////////////////////////////////////////////////////


#endif   /*  __MET_VX_DATA_2D_UGRID_H__  */


////////////////////////////////////////////////////////////////////////


