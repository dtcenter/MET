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
#include <string.h>
#include <cmath>
#include <cerrno>
#include <spawn.h>
#include <string>
#include <sys/wait.h>
#include <vector>

#include "vx_log.h"
#include "string_fxns.h"
#include "command_line.h"
#include "is_number.h"
#include "util_constants.h"
#include "file_exists.h"

using namespace std;


////////////////////////////////////////////////////////////////////////


   //
   //   Code for class CLOptionInfo
   //


////////////////////////////////////////////////////////////////////////


CLOptionInfo::CLOptionInfo()

{

init_from_scratch();

}


////////////////////////////////////////////////////////////////////////


CLOptionInfo::~CLOptionInfo()

{

clear();

}


////////////////////////////////////////////////////////////////////////


CLOptionInfo::CLOptionInfo(const CLOptionInfo & i)

{

init_from_scratch();

assign(i);

}


////////////////////////////////////////////////////////////////////////


CLOptionInfo & CLOptionInfo::operator=(const CLOptionInfo & i)

{

if ( this == &i )  return *this;

assign(i);

return *this;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfo::init_from_scratch()

{

clear();

return;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfo::clear()

{

option_text.clear();

Nargs = 0;

f = nullptr;

return;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfo::assign(const CLOptionInfo & i)

{

clear();

option_text = i.option_text;

Nargs = i.Nargs;

f = i.f;

return;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfo::dump(ostream & out, int depth) const

{

Indent prefix(depth);

out << prefix << "option_text = ";

if ( option_text.length() == 0 )  out << "(nul)\n";
else                              out << '\"' << option_text << "\"\n";

out << prefix << "Nargs       = " << Nargs << "\n";

out << prefix << "f           = " << (void *) f << "\n";

out.flush();

return;

}


////////////////////////////////////////////////////////////////////////


   //
   //   Code for class CLOptionInfoArray
   //


////////////////////////////////////////////////////////////////////////


CLOptionInfoArray::CLOptionInfoArray()

{

init_from_scratch();

}


////////////////////////////////////////////////////////////////////////


CLOptionInfoArray::~CLOptionInfoArray()

{

clear();

}


////////////////////////////////////////////////////////////////////////


CLOptionInfoArray::CLOptionInfoArray(const CLOptionInfoArray & a)

{

init_from_scratch();

assign(a);

}


////////////////////////////////////////////////////////////////////////


CLOptionInfoArray & CLOptionInfoArray::operator=(const CLOptionInfoArray & a)

{

if ( this == &a )  return *this;

assign(a);

return *this;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfoArray::init_from_scratch()

{

AllocInc = 16;   //  default value

clear();

return;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfoArray::clear()

{

e.clear();

// AllocInc = 16;   //  don't reset AllocInc


return;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfoArray::assign(const CLOptionInfoArray & a)

{

clear();

if ( a.n_elements() == 0 )  return;

add(a);

return;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfoArray::dump(ostream & out, int depth) const

{

Indent prefix(depth);

out << prefix << "Nelements = " << e.size() << "\n";
out << prefix << "Nalloc    = " << e.capacity() << "\n";
out << prefix << "AllocInc  = " << AllocInc  << "\n";

int j;

for(j=0; j<(int) e.size(); ++j)  {

   out << prefix << "Element # " << j << " ... \n";

   e[j].dump(out, depth + 1);

}

out.flush();

return;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfoArray::set_alloc_inc(int n)

{

if ( n < 0 )  {

   mlog << Error << "\nCLOptionInfoArray::set_alloc_int(int) -> "
        << "bad value ... " << n << "\n\n";

   exit ( 1 );

}

if ( n == 0 )  AllocInc = 16;   //  default value
else           AllocInc = n;

return;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfoArray::add(const CLOptionInfo & a)

{

e.push_back(a);

return;

}


////////////////////////////////////////////////////////////////////////


void CLOptionInfoArray::add(const CLOptionInfoArray & a)

{

int j;

e.reserve(e.size() + a.n_elements());

for (j=0; j<(a.n_elements()); ++j)  {

   add(a[j]);

}

return;

}


////////////////////////////////////////////////////////////////////////


CLOptionInfo & CLOptionInfoArray::operator[](int n) const

{

if ( (n < 0) || (n >= (int) e.size()) )  {

   mlog << Error << "\nCLOptionInfoArray::operator[](int) -> "
        << "range check error ... " << n << "\n\n";

   exit ( 1 );
}

return const_cast<CLOptionInfo &>(e[n]);

}


////////////////////////////////////////////////////////////////////////


int CLOptionInfoArray::lookup(const string & name) const

{

int j;
ConcatString cs = name;

for (j=0; j<(int) e.size(); ++j)  {

  if ( e[j].option_text == cs )  return j;

}

   //
   //  nope
   //

return -1;

}


////////////////////////////////////////////////////////////////////////


   //
   //  Code for class CommandLine
   //


////////////////////////////////////////////////////////////////////////


CommandLine::CommandLine()

{

init_from_scratch();

}


////////////////////////////////////////////////////////////////////////


CommandLine::~CommandLine()

{

clear();

}


////////////////////////////////////////////////////////////////////////


CommandLine::CommandLine(const CommandLine & c)

{

init_from_scratch();

assign(c);

}


////////////////////////////////////////////////////////////////////////


CommandLine & CommandLine::operator=(const CommandLine & c)

{

if ( this == &c )  return *this;

assign(c);

return *this;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::init_from_scratch()

{

clear();

}


////////////////////////////////////////////////////////////////////////


void CommandLine::clear()

{

args.clear();

options.clear();

ProgramName.clear();

Usage = nullptr;

AllowNumbers = false;

AllowUnrecognizedSwitches = false;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::assign(const CommandLine & c)

{

clear();

args = c.args;

options = c.options;

ProgramName = c.ProgramName;

Usage = c.Usage;

AllowNumbers = c.AllowNumbers;

return;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::dump(ostream & out, int depth) const

{

Indent prefix(depth);


out << prefix << "Program Name = ";

if ( ProgramName.length() > 0 )  out << '\"' << ProgramName << "\"\n";
else                             out << "(nul)\n";

out << prefix << "\n";

out << prefix << "Args ...\n";

args.dump(out, depth + 1);

out << prefix << "\n";

out << prefix << "Options ...\n";

options.dump(out, depth + 1);

out << prefix << "\n";

out << prefix << "AllowNumbers              = " << ( AllowNumbers ? "true" : "false" ) << "\n";
out << prefix << "AllowUnrecognizedSwitches = " << ( AllowUnrecognizedSwitches ? "true" : "false" ) << "\n";

return;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::set(int argc, char ** argv)

{

clear();

int j;

ProgramName = get_short_name(argv[0]);

for (j=1; j<argc; ++j)  {   //  j starts at one here, not zero

   args.add(argv[j]);

}


return;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::set(const StringArray & a)

{

clear();

int j;
ConcatString s;


ProgramName = get_short_name(a[0].c_str());

for (j=1; j<(a.n()); ++j)  {   //  j starts at one here, not zero

   s = a[j];

   args.add(s);

}


return;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::set(const StringArray & a, UsageFunction uf)

{

set(a);

set_usage(uf);


return;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::shift_down(int pos, int k)

{

   //
   //  any necessary error-checking is done by
   //
   //    StringArray::shift_down()
   //

args.shift_down(pos, k);

return;

}


////////////////////////////////////////////////////////////////////////


const string CommandLine::operator[](int k) const

{

   //
   //  any necessary error-checking is done by
   //
   //    StringArray::operator[](int)
   //

return args[k];

}


////////////////////////////////////////////////////////////////////////


bool CommandLine::has_option(const string & text) const

{

bool status;

status = ( args.has(text) == 1 );

return status;

}


////////////////////////////////////////////////////////////////////////


int CommandLine::next_option(int & option_index) const

{

int j, N;


N = args.n_elements();

for (j=0; j<N; ++j)  {

   if ( is_switch(args[j]) )  {

      if ( (args[j].compare("-help")  == 0) ||
           (args[j].compare("--help") == 0) )  do_help();

      if ( (args[j].compare("-version")  == 0) ||
           (args[j].compare("--version") == 0) )  show_version();

         //
         //  ignore -v and -log options
         //

      if ( (args[j].compare(verbosity_option) == 0) ||
           (args[j].compare(log_option)       == 0) )  continue;

      option_index = options.lookup(args[j]);

      if ( option_index >= 0 )  return j;

        //
        //  option not recognized
        //

      if ( AllowUnrecognizedSwitches )  continue;
      else {

         mlog << Error << "\nCommandLine::next_option() -> "
              << "unrecognized command-line switch \"" << args[j] << "\"\n\n";

         exit ( 1 );

      }

   }

}   //  for j

   //
   //  nope
   //

return -1;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::add(CLSetFunction func, const string & text, int n_args)

{

CLOptionInfo info;

info.option_text = text;

info.Nargs = n_args;

info.f = func;

options.add(info);


return;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::do_help() const

{

   //
   //  MET #3278 print usage with good exit status
   //

if ( Usage )  Usage(0);
else {

   mlog << Error << "\n" << ProgramName
        << ": no usage message available ... sorry.\n\n";

}

exit ( 1 );

}


////////////////////////////////////////////////////////////////////////


void CommandLine::show_version() const

{

cout << "\nMET Version:\t" << met_version << "\n";

   //
   //  print contents of version.txt
   //

ConcatString version_file;
version_file = replace_path("MET_BASE/version.txt");

 if ( file_exists(version_file.c_str()) )  {

   ifstream in;
   met_open(in, version_file.c_str());
   string line;

   if ( !in )  {
      mlog << Error << "\nCommandLine::show_version() -> "
           << "unable to open version file \""
           << version_file << "\"\n\n";
      exit(1);
   }

   while ( getline(in, line) )  cout << line << "\n";

   in.close();
}

cout << "\n";

   //
   //  MET #3278 print version with good exit status
   //

exit(0);

}


////////////////////////////////////////////////////////////////////////


void CommandLine::do_verbosity()

{

int i_arg;

   //
   //  use the last -v option
   //

args.has(verbosity_option, i_arg, false);

if ( i_arg >= 0 )  {

   mlog.set_verbosity_level(atoi(args[i_arg+1].c_str()));
   args.shift_down(i_arg, 2);

}

return;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::do_log()

{

int i_arg;

   //
   //  use the last -log option
   //

args.has(log_option, i_arg, false);

if ( i_arg >= 0 )  {

   //
   //  check if already opened by parse_mlog()
   //
   if ( !mlog.is_open() ) {

      mlog.open_log_file(args[i_arg+1]);

   }

   args.shift_down(i_arg, 2);

}

return;

}


////////////////////////////////////////////////////////////////////////


int CommandLine::length(int k) const

{

return args.length(k);

}


////////////////////////////////////////////////////////////////////////


void CommandLine::parse()

{

int j, index;
int N, M;
StringArray a;

   //
   //  parse -v and -log options first
   //

do_verbosity();

do_log();

while ( (j = next_option(index)) >= 0 )  {

   if ( index < 0 )  {

      mlog << Error << "\n" << ProgramName << ": unrecognized command-line switch: \"" << args[j] << "\"\n\n";

      if ( Usage )  Usage(1);

      exit ( 1 );

   }

      //
      //  set up the arguments
      //

   N = options[index].Nargs;

   if ( N < 0 )  {

      M = get_unlimited_args (a, j + 1);

   } else {

      M = N;

      get_n_args(a, N, args[j], j + 1);

   }

   args.shift_down(j, M + 1);

      //
      //  call the function
      //

   options[index].f(a);

}   //  while

   //
   //  done
   //

return;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::parse_mlog()

{

   //
   //  parse only the -v and -log options
   //

do_verbosity();

do_log();

return;

}


////////////////////////////////////////////////////////////////////////


void CommandLine::get_n_args(StringArray & a, const int Nargs,
                             const string & switch_name, const int pos)

{

a.clear();

if ( Nargs == 0 )  return;

int j, k;


for (j=0; j<Nargs; ++j)  {

   k = j + pos;

   if ( k >= args.n_elements() )  {

      mlog << Error << "\nCommandLine::get_n_args() -> "
           << "too few arguments to command-line switch \""
           << switch_name << "\"\n\n";

      exit ( 1 );

   }

   if ( is_switch(args[k]) )  {

      mlog << Error << "\nCommandLine::get_n_args() -> "
           << "too few arguments to command-line switch \""
           << switch_name << "\"\n\n";

      exit ( 1 );

   }

   a.add(args[k]);

}   //  for j

   //
   //  done
   //

return;

}


////////////////////////////////////////////////////////////////////////


int CommandLine::get_unlimited_args(StringArray & a, const int pos)

{

int k, count;


a.clear();

count = 0;

while ( true )  {

   k = pos + count;

   if ( k >= args.n_elements() )  break;

   if ( is_switch(args[k]) )  break;

   a.add(args[k]);

   ++count;

}   //  while


   //
   //  done
   //

return count;

}


////////////////////////////////////////////////////////////////////////


bool CommandLine::is_switch(const string & text) const

{

if ( text.empty() )  {

   mlog << Error << "\nCommandLine::is_switch(const string &) const -> "
        << "empty string!\n\n";

   exit ( 1 );

}

if ( text[0] != '-' )  return false;

if ( AllowNumbers && is_number(text.c_str()) )  return false;

return true;

}


////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////


   //
   //  Run cmd[0] with cmd[1...] as its arguments, without a shell, and
   //  wait for it to finish.  Returns the wait status, as system() does,
   //  or -1 if the command could not be run.
   //

int spawn_command(const StringArray & cmd)

{

extern char ** environ;   //  POSIX's

const char *method_name = "spawn_command() -> ";

if ( cmd.n() == 0 )  {

   mlog << Error << "\n" << method_name
        << "no command specified!\n\n";

   return -1;

}

   //
   //  posix_spawnp() wants modifiable strings, so hand it copies that
   //  stay alive while it runs
   //

vector<vector<char>> args;

for (int j=0; j<cmd.n(); ++j)  {

   const string s = cmd[j];

   args.emplace_back(s.c_str(), s.c_str() + s.length() + 1);

}

vector<char *> argv;

for (auto & a : args)  argv.push_back(a.data());

argv.push_back(nullptr);

pid_t pid;

int status = posix_spawnp(&pid, argv[0], nullptr, nullptr,
                          argv.data(), environ);

if ( status != 0 )  {

   mlog << Error << "\n" << method_name
        << "unable to run \"" << cmd[0] << "\" ... "
        << strerror(status) << "\n\n";

   return -1;

}

if ( waitpid(pid, &status, 0) != pid )  {

   mlog << Error << "\n" << method_name
        << "unable to wait for \"" << cmd[0] << "\" ... "
        << strerror(errno) << "\n\n";

   return -1;

}

return status;

}


////////////////////////////////////////////////////////////////////////


   //
   //  Split text on whitespace and add each word to cmd as a separate
   //  argument.  spawn_command() runs no shell, so a value such as
   //  MET_PYTHON_EXE="/usr/bin/env python3" must be split here.
   //  Returns the number of words added.
   //

int add_command_words(StringArray & cmd, const char * text)

{

if ( ! text )  return 0;

const StringArray words = ConcatString(text).split(command_word_delims);

for (int j=0; j<words.n(); ++j)  cmd.add(words[j]);

return words.n();

}


////////////////////////////////////////////////////////////////////////


   //
   //  Add the words of the MET_PYTHON_EXE value to cmd.  A value that is
   //  empty or all whitespace holds no words, so exit with an error
   //  naming the caller rather than try to run the wrapper script
   //  as if it were the executable.
   //

void add_python_exe_or_exit(StringArray & cmd, const char * python_exe,
                            const char * caller)

{

if ( add_command_words(cmd, python_exe) == 0 )  {

   mlog << Error << "\n" << caller
        << "the MET_PYTHON_EXE environment variable is set but empty! "
        << "Set it to the path of a Python executable or unset it.\n\n";

   exit ( 1 );

}

return;

}


////////////////////////////////////////////////////////////////////////


   //
   //  Log cmd at Debug(4) under the given description, run it with
   //  spawn_command(), and exit if it fails.  Caller names the calling
   //  function for the error message.
   //

void spawn_command_or_exit(const StringArray & cmd, const char * description,
                           const char * caller)

{

mlog << Debug(4) << description << ":\n\t" << cmd.serialize(" ") << "\n";

if ( int status = spawn_command(cmd); status )  {

   mlog << Error << "\n" << caller
        << "command \"" << cmd.serialize(" ") << "\" failed ... status = "
        << status << "\n\n";

   exit ( 1 );

}

return;

}


////////////////////////////////////////////////////////////////////////

