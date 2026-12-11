// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*
// ** Copyright UCAR (c) 1992 - 2026
// ** University Corporation for Atmospheric Research (UCAR)
// ** National Center for Atmospheric Research (NCAR)
// ** Research Applications Lab (RAL)
// ** P.O.Box 3000, Boulder, Colorado, 80307-3000, USA
// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*


////////////////////////////////////////////////////////////////////////


#ifndef  __COMMAND_LINE_H__
#define  __COMMAND_LINE_H__


////////////////////////////////////////////////////////////////////////


#include <vector>

#include "concat_string.h"
#include "string_array.h"


////////////////////////////////////////////////////////////////////////


static const char verbosity_option [] = "-v";

static const char log_option       [] = "-log";


////////////////////////////////////////////////////////////////////////


typedef void (*CLSetFunction)(const StringArray &);   //  command-line set function

typedef void (*UsageFunction)(int);   //  usage function


////////////////////////////////////////////////////////////////////////


class CLOptionInfo {   //  command-line option info

   private:

      void init_from_scratch();

      void assign(const CLOptionInfo &);

   public:

      CLOptionInfo();
     ~CLOptionInfo();
      CLOptionInfo(const CLOptionInfo &);
      CLOptionInfo & operator=(const CLOptionInfo &);

      void clear();

      void dump(std::ostream &, int = 0) const;


      ConcatString option_text;

      int Nargs;   //  -1 for arbitrary number

      CLSetFunction f;   //  not allocated

};


////////////////////////////////////////////////////////////////////////


class CLOptionInfoArray {

   private:

      void init_from_scratch();

      void assign(const CLOptionInfoArray &);

      void extend(int);



      int AllocInc;

      std::vector<CLOptionInfo> e;


   public:

      CLOptionInfoArray();
     ~CLOptionInfoArray();
      CLOptionInfoArray(const CLOptionInfoArray &);
      CLOptionInfoArray & operator=(const CLOptionInfoArray &);

      void clear();

      void dump(std::ostream &, int = 0) const;

      void set_alloc_inc(int = 0);   //  0 means default value (16)

      int n_elements() const;

      void add(const CLOptionInfo &);
      void add(const CLOptionInfoArray &);

      CLOptionInfo & operator[](int) const;

      int lookup(const std::string &) const;

};


////////////////////////////////////////////////////////////////////////


inline int CLOptionInfoArray::n_elements() const { return (int) e.size(); }


////////////////////////////////////////////////////////////////////////


class CommandLine {

   private:

      void init_from_scratch();

      void assign(const CommandLine &);

      void do_help() const;

      void show_version() const;

      void do_verbosity();

      void do_log();

      void get_n_args(StringArray &, const int Nargs,
                      const std::string & switch_name, const int pos);

      int  get_unlimited_args(StringArray &, const int pos);

      StringArray args;

      CLOptionInfoArray options;

      ConcatString ProgramName;

      UsageFunction Usage;

      bool AllowNumbers;   //  default: false

      bool AllowUnrecognizedSwitches;   //  default: false

      bool is_switch(const std::string &) const;

   public:

      CommandLine();
     ~CommandLine();
      CommandLine(const CommandLine &);
      CommandLine & operator=(const CommandLine &);

      void clear();

      void dump(std::ostream &, int depth = 0) const;

         //
         //  set stuff
         //

      void set(int argc, char ** argv);                  //  includes argv[0]

      void set(const StringArray &);                     //  includes argv[0]
      void set(const StringArray &, UsageFunction);      //  includes argv[0]

      void set_usage(UsageFunction);

      void allow_numbers();

      void allow_unrecognized_switches();

         //
         //  get stuff
         //

      int n() const;  //  # of elements

      int max_length() const;

      int length(int) const;   //  length of jth arg

      bool has_option(const std::string &) const;

      int next_option(int & index) const;   //  -1 if no option found

         //
         //  do stuff
         //

      void shift_down(int pos, int k);

      const std::string operator[](int) const;

      void parse();

      void parse_mlog();

      void add(CLSetFunction, const std::string & text, int n_args);   //  n_args not including switch

};


////////////////////////////////////////////////////////////////////////


inline int CommandLine::n() const { return args.n_elements(); }

inline int CommandLine::max_length() const { return args.max_length(); }

inline void CommandLine::set_usage(UsageFunction f) { Usage = f;  return; }

inline void CommandLine::allow_numbers() { AllowNumbers = true;  return; }

inline void CommandLine::allow_unrecognized_switches() { AllowUnrecognizedSwitches = true;  return; }


////////////////////////////////////////////////////////////////////////

   //
   //  Run cmd without a shell and return its wait status
   //

extern int spawn_command(const StringArray & cmd);


////////////////////////////////////////////////////////////////////////

   //
   //  Whitespace that separates command words
   //

static const char command_word_delims [] = " \t\n\r\f\v";

   //
   //  Add the words of text to cmd and return how many
   //

extern int add_command_words(StringArray & cmd, const char * text);


////////////////////////////////////////////////////////////////////////

   //
   //  Add the MET_PYTHON_EXE words to cmd, or exit if there are none
   //

extern void add_python_exe_or_exit(StringArray & cmd, const char * python_exe,
                                   const char * caller);


////////////////////////////////////////////////////////////////////////

   //
   //  Run cmd with spawn_command(), or exit if it fails
   //

extern void spawn_command_or_exit(const StringArray & cmd, const char * description,
                                  const char * caller);


////////////////////////////////////////////////////////////////////////


#endif   /*  __COMMAND_LINE_H__  */


////////////////////////////////////////////////////////////////////////


