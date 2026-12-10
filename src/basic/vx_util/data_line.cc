// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*
// ** Copyright UCAR (c) 1992 - 2026
// ** University Corporation for Atmospheric Research (UCAR)
// ** National Center for Atmospheric Research (NCAR)
// ** Research Applications Lab (RAL)
// ** P.O.Box 3000, Boulder, Colorado, 80307-3000, USA
// *=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*=*


////////////////////////////////////////////////////////////////////////


#include <regex>
#include <iostream>
#include <fstream>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
#include <cstdio>
#include <cmath>

#include "vx_util.h"

#include "data_line.h"
#include "vx_log.h"

#ifdef WITH_PYTHON
#include "python_line.h"
#endif  /*  WITH_PYTHON  */

using namespace std;


////////////////////////////////////////////////////////////////////////


   //
   //  Code for class DataLine
   //


////////////////////////////////////////////////////////////////////////


DataLine::DataLine()

{

init_from_scratch();

}


////////////////////////////////////////////////////////////////////////


DataLine::~DataLine()

{

LineNumber = N_items = N_ints = N_chars = 0;

File = (LineDataFile *) nullptr;

}


////////////////////////////////////////////////////////////////////////


DataLine::DataLine(const DataLine & a)

{

init_from_scratch();

assign(a);

}


////////////////////////////////////////////////////////////////////////


DataLine & DataLine::operator=(const DataLine & a)

{

if ( this == &a )  return *this;

assign(a);

return *this;

}


////////////////////////////////////////////////////////////////////////


void DataLine::init_from_scratch()

{

LineNumber = N_items = 0;

N_items = 0;

N_chars = N_ints = 0;

Delimiter.assign(dataline_default_delim);

File = (LineDataFile *) nullptr;

AllowEmptyColumns = false;

IsHeader = false;

return;

}


////////////////////////////////////////////////////////////////////////


void DataLine::clear()

{

Line.clear();
Items.clear();

LineNumber = 0;

N_items = 0;

File = (LineDataFile *) nullptr;


return;

}


////////////////////////////////////////////////////////////////////////


void DataLine::assign(const DataLine & a)

{

clear();

Line = a.Line;
Items = a.Items;

N_items = a.N_items;

LineNumber = a.LineNumber;

File = a.File;


return;

}


////////////////////////////////////////////////////////////////////////


void DataLine::dump(ostream & out, int depth) const

{

int j;
ConcatString cs;
Indent prefix(depth);


out << prefix << "N_items        = " << N_items     << "\n";
out << prefix << "N_chars        = " << N_chars     << "\n";
out << prefix << "N_ints         = " << N_ints      << "\n";
out << prefix << "LineNumber     = " << LineNumber  << "\n";

out << prefix << "\n";

if ( N_items == 0 )  { out.flush();  return; }

for (j=0; j<N_items; ++j)  {

   cs.format("Item[%2d]       = \"", j);

   out << prefix << cs << Items[j] << "\"\n";

   if ( (j%5) == 4 )  out << prefix << '\n';

   out.flush();

}

   //
   //  done
   //

out.flush();

return;

}


////////////////////////////////////////////////////////////////////////


void DataLine::set_item(int k, const ConcatString &item_cs)

{

if ( (k < 0) || (k >= N_items) )  {

   ConcatString cs = (File ? File->filename() : "");

   mlog << Error << "\nDataLine::set_item(int) -> "
        << "range check error setting line number " << LineNumber
        << ", item number " << k+1 << " of " << N_items
        << " from file \"" << cs << "\"\n\n";

   exit ( 1 );

}

Items[k] = item_cs;

return;

}


////////////////////////////////////////////////////////////////////////


const char * DataLine::get_item(int k) const

{

if ( (k < 0) || (k >= N_items) )  {

   ConcatString cs = (File ? File->filename() : "");

   mlog << Error << "\nDataLine::get_item(int) -> "
        << "range check error reading line number " << LineNumber
        << ", item number " << k+1 << " of " << N_items
        << " from file \"" << cs << "\"\n\n";

   exit ( 1 );

}

return Items[k].c_str();

}


////////////////////////////////////////////////////////////////////////


const LineDataFile * DataLine::get_file() const

{

return File;

}


////////////////////////////////////////////////////////////////////////


const char * DataLine::operator[](int k) const

{

const char * c = get_item(k);

return c;

}


////////////////////////////////////////////////////////////////////////


int DataLine::max_item_width() const

{

if ( Line.empty() )  return 0;

int j, n, w;

n = 0;

for (j=0; j<N_items; ++j)  {

   w = Items[j].size();

   if ( w > n )  n = w;

}


return n;

}


////////////////////////////////////////////////////////////////////////


int DataLine::read_line(LineDataFile * ldf)

{

clear();

size_t pos, count;

pos = 0;
count = 0;

   //
   //  get a line from the file
   //

if ( ! read_single_text_line(ldf) )  { clear();  return 0; }

   //
   //  parse the line
   //

size_t len, tpos = std::string::npos;

if (0 == Line.find_first_not_of(Delimiter)) { // no leading delimiter
    ++count;
    Items.emplace_back(Line.substr(pos, Line.find_first_of(Delimiter, pos) - pos));
}
while ((tpos = Line.substr(pos).find_first_of(Delimiter)) != std::string::npos)  {
    len = Line.substr(pos+tpos).find_first_not_of(Delimiter);
    if (len == std::string::npos)  // delims at the end of the line, or delim-only line
        break;
    pos += tpos + len;
    
    ++count;
    Items.emplace_back(Line.substr(pos, Line.find_first_of(Delimiter, pos) - pos));
}

N_items = count;

LineNumber = ldf->last_line_number() + 1;


return 1;

}


////////////////////////////////////////////////////////////////////////


int DataLine::read_line_empty_columns(LineDataFile * ldf)

{

clear();

   //
   //  get a line from the file
   //

if ( ! read_single_text_line(ldf) )  { clear();  return 0; }

   //
   //  parse the line
   //
   //  MET #3580 Construct the delimiter regex only when the
   //  delimiter changes, since this is called for every line
   //

static thread_local string del_str;
static thread_local regex del;

if ( del_str.empty() || del_str != Delimiter )  {
   del = regex(Delimiter);
   del_str = Delimiter;
}

   //
   // Create a regex_token_iterator to split the string
   //

sregex_token_iterator it(Line.begin(), Line.end(), del, -1);

   //
   // End iterator for the regex_token_iterator
   //

sregex_token_iterator end;

   //
   // Store each token
   //

while (it != end) {
   Items.emplace_back(*it);
   ++it;
}

   //
   // Append empty item if string ends with a delimiter
   //

if ( Delimiter.find(Line.back()) != string::npos )  Items.emplace_back(""); 

N_items = (int) Items.size();

LineNumber = ldf->last_line_number() + 1;


return 1;

}


////////////////////////////////////////////////////////////////////////


int DataLine::read_fwf_line(LineDataFile * ldf, const int *wdth, int n_wdth)

{

const char *method_name = "DataLine::read_fwf_line() -> ";

clear();

ifstream & f = *(ldf->in);

if ( !f )  return 0;

File = ldf;

int i, j;
char buf[max_str_len];
char c;
int start, pos, count;
int null_char_count;

   //
   //  get a line from the file using the specified widths
   //

null_char_count = pos = count = 0;

int line_len;
for( i=0; i<n_wdth; i++ )  {
   line_len = wdth[i];
   if (wdth[i] >= max_str_len) {
      line_len = (max_str_len-1);
      mlog << Warning
           << "\n" << method_name << "the line length " << wdth[i] << " for "
           << i << "-th line is bigger than allocatcated buffer ("
           << max_str_len << ").\n\n";
   }

   if ( !f )  { clear();  return 0; }

   ++count;
   
   //
   //  get the next entry
   //
   f.read(buf, line_len);

   //
   //  store the offset to this entry
   //
   start = pos;

   //
   //  store this entry
   //
   for( j=0; j<line_len; j++ )  {

     Line += buf[j]; pos++;

     //
     //  check for embedded newline
     //
     if(buf[j] == '\0') {
        Line[pos-1] = ' ';
        null_char_count++;
     }
     else if(buf[j] == '\n') {
        mlog << Warning
             << "\n" << method_name
             << "Encountered newline while parsing line "
             << ldf->last_line_number() + 1 << ".\n\n";
     }
   }
   
   Items.emplace_back(Line.substr(start, pos-start));

   //
   //  null terminate the entry
   //
   Line += '\0';
   pos++;
}

if (null_char_count > 0)
   mlog << Warning
        << "\n" << method_name
        << "Encountered " << null_char_count << " null character"
        << (null_char_count==1?"":"s") << " while parsing line "
        << ldf->last_line_number() + 1 << ".\n\n";
   
   //
   //  advance to the end of the line
   //

while ( f.get(c) )  {

   if ( !f )  { clear();  return 0; }

   if ( c == '\n' )  break;
}


if ( !f )  { clear();  return 0; }

N_items = count;

LineNumber = ldf->last_line_number() + 1;


return 1;

}


////////////////////////////////////////////////////////////////////////


bool DataLine::is_ok() const

{

if ( N_items == 0 )  return false;

return true;

}


////////////////////////////////////////////////////////////////////////


bool DataLine::is_header() const

{

return IsHeader;

}


////////////////////////////////////////////////////////////////////////


void DataLine::set_delimiter(const char *delimiter)

{

Delimiter.assign(delimiter);

}


////////////////////////////////////////////////////////////////////////


bool DataLine::read_single_text_line(LineDataFile * ldf)

{

if ( !ldf )  return false;

#ifdef  WITH_PYTHON

PyLineDataFile * pldf = dynamic_cast<PyLineDataFile *>(ldf);

if ( pldf )  {

   const bool status = read_py_single_text_line(pldf);

   return status;

}

#endif   /*  WITH_PYTHON  */

ifstream & f = *(ldf->in);

if ( !f )  return false;

File = ldf;

char c;


while ( f.get(c) )  {

   if ( !f )  return false;

   if ( c == '\n' )  { break; }

   Line += c;

}

if ( !f )  return false;


return true;

}


////////////////////////////////////////////////////////////////////////


#ifdef  WITH_PYTHON

bool DataLine::read_py_single_text_line(PyLineDataFile * pldf)

{

bool status = false;
ConcatString s;

status = pldf->next_line(s);

if ( ! status )  return false;

Line = s.text();

return true;

}

#endif   /*  WITH_PYTHON  */


////////////////////////////////////////////////////////////////////////


   //
   //  Code for class LineDataFile
   //


////////////////////////////////////////////////////////////////////////


LineDataFile::LineDataFile()

{

init_from_scratch();

}


////////////////////////////////////////////////////////////////////////


LineDataFile::~LineDataFile()

{

try { close(); }
catch(...) {
   //  a destructor must not propagate exceptions.  fputs is used
   //  rather than mlog or cerr because neither is guaranteed not
   //  to throw, which would defeat the purpose of this catch.
   fputs("\nWARNING: LineDataFile::~LineDataFile() -> "
         "ignoring exception thrown during cleanup\n\n", stderr);
}

}


////////////////////////////////////////////////////////////////////////


LineDataFile::LineDataFile(const LineDataFile &)

{

mlog << Error << "\nLineDataFile::LineDataFile(const LineDataFile &) -> "
     << "should never be called!\n\n";

exit ( 1 );

}


////////////////////////////////////////////////////////////////////////


LineDataFile & LineDataFile::operator=(const LineDataFile &)

{

mlog << Error << "\nLineDataFile::operator=(const LineDataFile &) -> "
     << "should never be called!\n\n";

exit ( 1 );

}


////////////////////////////////////////////////////////////////////////


void LineDataFile::init_from_scratch()

{

in.reset();

Last_Line_Number = 0;

Header.clear();

Header.set_ignore_case(true);


return;

}


////////////////////////////////////////////////////////////////////////


int LineDataFile::open(const char * path)

{

close();

in = std::make_unique<std::ifstream>();

if ( !in )  {

   mlog << Error << "\nLineDataFile::open(const char *) -> "
        << "can't allocate input stream\n\n";

   exit ( 1 );

}

met_open((*in), path);

if ( !(*in) )  {

   return 0;

}

   //
   //  get filename
   //


Filename.assign(path);
ShortFilename.assign(get_short_name(path));


   //
   //  done
   //

Last_Line_Number = 0;

return 1;

}


////////////////////////////////////////////////////////////////////////


void LineDataFile::close()

{

if ( in )  {

   in->close();

   in.reset();

}

Last_Line_Number = 0;

return;

}

////////////////////////////////////////////////////////////////////////


void LineDataFile::rewind()

{

   //
   //  clear any error status and rewind to beginning
   //

if ( in )  {

   in->clear();

   in->seekg(0, ios::beg);

   Last_Line_Number = 0;

}

return;

}


////////////////////////////////////////////////////////////////////////


int LineDataFile::ok() const

{

if ( !in )  return 0;

if ( !(*in) )  return 0;


return 1;

}


////////////////////////////////////////////////////////////////////////


int LineDataFile::operator>>(DataLine & a)

{

int status;

do {

   if ( a.allow_empty_columns() ) status = a.read_line_empty_columns(this);
   else                           status = a.read_line(this);

   if ( !status ) return 0;

   ++Last_Line_Number;

   if ( a.is_header() ) set_header(a);

} while ( !(a.is_ok()) );


return 1;

}


////////////////////////////////////////////////////////////////////////
//
//  Read the next line but do not move the read pointer
//
////////////////////////////////////////////////////////////////////////


int LineDataFile::peek_line(DataLine & a)

{

int status = 0;

if ( ok() ) {

   int cur_pos = in->tellg();

   status = a.read_line(this);

   in->seekg(cur_pos);

}

return status;

}


////////////////////////////////////////////////////////////////////////


void LineDataFile::set_header(DataLine & a)

{

int j;

Header.clear();

for (j=0; j<a.n_items(); ++j)  {

   Header.add(a.get_item(j));

}

 
return;

}


////////////////////////////////////////////////////////////////////////


int LineDataFile::read_fwf_line(DataLine & a, const int *wdth, int n_wdth)

{

int status;

do {

   status = a.read_fwf_line(this, wdth, n_wdth);

   if ( !status ) return 0;

   ++Last_Line_Number;

} while ( !(a.is_ok()) );


return 1;

}


////////////////////////////////////////////////////////////////////////


   //
   //  Code for class LineDataFiles
   //


////////////////////////////////////////////////////////////////////////


LineDataFiles::LineDataFiles()

{

init_from_scratch();

}


////////////////////////////////////////////////////////////////////////


LineDataFiles::~LineDataFiles()

{

try { clear(); }
catch(...) {
   //  a destructor must not propagate exceptions.  fputs is used
   //  rather than mlog or cerr because neither is guaranteed not
   //  to throw, which would defeat the purpose of this catch.
   fputs("\nWARNING: LineDataFiles::~LineDataFiles() -> "
         "ignoring exception thrown during cleanup\n\n", stderr);
}

}


////////////////////////////////////////////////////////////////////////


LineDataFiles::LineDataFiles(const LineDataFiles &j)

{

init_from_scratch();

assign(j);

}


////////////////////////////////////////////////////////////////////////


LineDataFiles & LineDataFiles::operator=(const LineDataFiles &j)

{

if(this == &j) return *this;

assign(j);

return *this;

}


////////////////////////////////////////////////////////////////////////


void LineDataFiles::init_from_scratch()

{

clear();

return;

}


////////////////////////////////////////////////////////////////////////


void LineDataFiles::clear()

{

close();

Filenames.clear();

return;

}


////////////////////////////////////////////////////////////////////////


void LineDataFiles::assign(const LineDataFiles &j)

{

clear();

Filenames = j.Filenames;

return;

}


////////////////////////////////////////////////////////////////////////


void LineDataFiles::add(const char * path)

{

Filenames.emplace_back(path);

return;

}


////////////////////////////////////////////////////////////////////////


void LineDataFiles::add(const string &s)

{

Filenames.emplace_back(s);

return;

}


////////////////////////////////////////////////////////////////////////


void LineDataFiles::add(const vector<string> &v)

{

Filenames.insert(Filenames.end(), v.begin(), v.end());

return;

}


////////////////////////////////////////////////////////////////////////


bool LineDataFiles::open()

{

close();

   //
   // check for at least one file to read
   //

if ( Filenames.empty() )  {

   mlog << Warning << "\nLineDataFiles::open() -> "
        << "no files to open\n\n";

   return false;

}

   //
   // open the first file for reading
   //

CurFileNumber = 0;

if( !CurLDF.open(Filenames[CurFileNumber].c_str()) ) {
   mlog << Error << "\nLineDataFiles::operator>>(DataLine &) -> "
        << "can't open file \"" << Filenames[CurFileNumber]
        << "\" for reading\n\n";
   exit ( 1 );
}

   //
   // list file being read
   //

mlog << Debug(3) << "Reading file " << CurFileNumber + 1
     << " of " << Filenames.size() << ": " << Filenames[CurFileNumber]
     << "\n";

return true;

}


////////////////////////////////////////////////////////////////////////


void LineDataFiles::close()

{

CurLDF.close();

CurFileNumber = -1;

return;

}


////////////////////////////////////////////////////////////////////////


void LineDataFiles::rewind()

{

open();

return;

}


////////////////////////////////////////////////////////////////////////


int LineDataFiles::operator>>(DataLine & a)

{

   // Open the first file, if needed

if ( CurFileNumber < 0 )  open();

   // Attempt to read from the current file

int status = CurLDF >> a;

   // MET #2698 skip to the next file until a line is read

while ( !status )  {

   // Report a file that ended before its last line
   if ( CurLDF.ok() )  {
      mlog << Debug(2) << "Stopped reading file " << CurFileNumber + 1
           << " of " << Filenames.size() << " at unreadable line "
           << CurLDF.last_line_number() + 1 << ": "
           << Filenames[CurFileNumber] << "\n";
   }

   // Check for the last file
   if ( CurFileNumber + 1 >= static_cast<int>(Filenames.size()) )  return 0;

   // Increment the file index
   CurFileNumber++;

   // Open the next file
   CurLDF.close();

   if( !CurLDF.open(Filenames[CurFileNumber].c_str()) ) {
      mlog << Error << "\nLineDataFiles::operator>>(DataLine &) -> "
           << "can't open file \"" << Filenames[CurFileNumber]
           << "\" for reading\n\n";
      exit ( 1 );
   }

   // List file being read
   mlog << Debug(3) << "Reading file " << CurFileNumber + 1
        << " of " << Filenames.size() << ": " << Filenames[CurFileNumber]
        << "\n";

   // Read the next line
   status = CurLDF >> a;

} // end while

return status;

}


////////////////////////////////////////////////////////////////////////


   //
   //  Code for misc functions
   //


////////////////////////////////////////////////////////////////////////


ostream & operator<<(ostream & out, const DataLine & L)

{

if ( L.n_items() == 0 )  return out;

size_t j;

for (j = 0; j < L.Items.size(); j++) {
    out << L.Items[j];
    if (j < (L.Items.size() - 1))
        out << ' ';
}

out.put('\n');

out.flush();


return out;

}


////////////////////////////////////////////////////////////////////////


Logger & operator<<(Logger & lgr, const DataLine & L)

{

if ( L.n_items() == 0 )  return lgr;

for (size_t j = 0; j < L.Items.size(); j++) {
    lgr << L.Items[j];
    if (j < (L.Items.size() - 1))
        lgr << ' ';
}

lgr << '\n';


return lgr;

}


////////////////////////////////////////////////////////////////////////
