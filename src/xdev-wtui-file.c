/*
 * Copyright (c) 2024-2026 xDev-Language
 *
 * Library...: xDev-WTUI
 * File......: xdev-wtui-file.c
 *
 */

/* The file functions: the names of the files are UTF-8 on every system (on Windows they are
   given to the system as UTF-16, so Polish letters in a name work). MemoRead() and MemoWrit()
   take a name without a path from the current directory and write and read the texts as they
   are, without a change of the line ends; File() looks in Set( _SET_DEFAULT ) and
   Set( _SET_PATH ). FOpen(), FCreate(), FRead(), FWrite(), FSeek() and FClose() work on the
   numbers of the files of the system. The other functions take a name without a directory from
   the current one, as Directory() does; FError() gives the numbers of the errors of DOS */

#if defined( _WIN32 )
   #define WIN32_LEAN_AND_MEAN
   #define SetCursor WinSetCursor
   #include <windows.h>
   #undef SetCursor
   #include <direct.h>
   #include <fcntl.h>
   #include <io.h>
   #include <share.h>
   #include <sys/stat.h>

   #define FILEIO_READ       _O_RDONLY
   #define FILEIO_WRITE      _O_WRONLY
   #define FILEIO_READWRITE  _O_RDWR
#else
   #define _POSIX_C_SOURCE 200809L
   #define _FILE_OFFSET_BITS 64
   #include <dirent.h>
   #include <fcntl.h>
   #include <sys/stat.h>
   #include <unistd.h>

   #define FILEIO_READ       O_RDONLY
   #define FILEIO_WRITE      O_WRONLY
   #define FILEIO_READWRITE  O_RDWR
#endif

#include <errno.h>

#include "xdev-wtui-internal.h"
#include "xdev-wtui-fileio.h"

#define FILE_EOF    0x1A   /* Ctrl+Z, the end of a text file of DOS */
#define FILE_CHUNK  65536  /* the first size of the buffer of MemoRead() */

#if defined( _WIN32 )
   #define FILE_SEPARATOR '\\'
#else
   #define FILE_SEPARATOR '/'
#endif

/* ---------------------------------------------------------------------------------------------
   File: helpers
   --------------------------------------------------------------------------------------------- */

// T: character ends the directory part of a name: / (and \ and the : of a drive on Windows)
static xBool fileIsSeparator( char character )
{
#if defined( _WIN32 )
   return character == '/' || character == '\\' || character == ':';
#else
   return character == '/';
#endif
}

// T: name has a directory (or a drive) in it
static xBool fileHasPath( const char *name )
{
   for( ; *name; ++name )
   {
      if( fileIsSeparator( *name ) )
         return T;
   }

   return F;
}

// The first length bytes of directory and name joined, with a separator between them when
// directory is not empty and does not end with one; xfree() releases it
static char *fileJoin( const char *directory, size_t length, const char *name )
{
   size_t nameLength = strlen( name );
   char  *result = xgrab( length + nameLength + 2 );

   memcpy( result, directory, length );
   if( length > 0 && !fileIsSeparator( directory[ length - 1 ] ) )
      result[ length++ ] = FILE_SEPARATOR;

   memcpy( result + length, name, nameLength + 1 );

   return result;
}

// The character at *text, moved past it: upper case on Windows, where names do not tell upper
// and lower case apart; a wrong byte of UTF-8 gives a value of its own above Unicode
static uint32_t fileChar( const char **text )
{
   size_t   offset = 0;
   uint32_t character;

   if( !utf8Decode( *text, strlen( *text ), &offset, &character ) )
      character = 0x110000 + ( unsigned char )**text;

   *text += offset;

#if defined( _WIN32 )
   return transformUpper( character );
#else
   return character;
#endif
}

// T: the character at *pattern, ? for any one, matches the character at *name; both are moved
// past them
static xBool fileSame( const char **pattern, const char **name )
{
   uint32_t wanted = fileChar( pattern );
   uint32_t found = fileChar( name );

   return wanted == '?' || wanted == found;
}

// T: name matches pattern: * stands for any characters, also none, ? for exactly one character,
// the rest for itself
static xBool fileWildcard( const char *pattern, const char *name )
{
   const char *star = NULL;
   const char *retry = NULL;

   while( *name )
   {
      const char *patternNext = pattern;
      const char *nameNext = name;

      if( *pattern == '*' )
      {
         star = ++pattern;
         retry = name;
      }
      else if( *pattern && fileSame( &patternNext, &nameNext ) )
      {
         pattern = patternNext;
         name = nameNext;
      }
      else if( star )
      {
         fileChar( &retry );
         pattern = star;
         name = retry;
      }
      else
         return F;
   }

   while( *pattern == '*' )
      ++pattern;

   return *pattern == '\0';
}

// The last part of name, after its directory
static const char *fileLastPart( const char *name )
{
   const char *last = name;

   for( ; *name; ++name )
   {
      if( fileIsSeparator( *name ) )
         last = name + 1;
   }

   return last;
}

#if defined( _WIN32 )

// T: name is a file, not a directory; hidden files count
static xBool fileIsFile( const char *name )
{
   wchar_t *wide = ( wchar_t * )utf8ToUtf16Alloc( name, strlen( name ), NULL );
   DWORD    attributes = GetFileAttributesW( wide );

   xfree( wide );

   return attributes != INVALID_FILE_ATTRIBUTES && ( attributes & FILE_ATTRIBUTE_DIRECTORY ) == 0;
}

// T: a file, not a directory, matches spec, a name that may have the wildcards * and ? in its
// last part; hidden files count. The system only lists the directory, the match is fileWildcard()
// (the matching of the system lets ? match no character and * match the short 8.3 names)
static xBool fileExists( const char *spec )
{
   const char      *pattern = fileLastPart( spec );
   char            *all;
   wchar_t         *wide;
   HANDLE           find;
   WIN32_FIND_DATAW data;
   xBool            found = F;

   if( !strpbrk( pattern, "*?" ) )
      return fileIsFile( spec );

   all = fileJoin( spec, ( size_t )( pattern - spec ), "*" );
   wide = ( wchar_t * )utf8ToUtf16Alloc( all, strlen( all ), NULL );
   find = FindFirstFileW( wide, &data );
   xfree( wide );
   xfree( all );
   if( find == INVALID_HANDLE_VALUE )
      return F;

   do
   {
      if( ( data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ) == 0 )
      {
         char *name = utf16ToUtf8Alloc( ( const uint16_t * )data.cFileName, wcslen( data.cFileName ), NULL );

         found = fileWildcard( pattern, name );
         xfree( name );
      }
   }
   while( !found && FindNextFileW( find, &data ) );

   FindClose( find );

   return found;
}

#else

// T: name is a file, not a directory; hidden files count
static xBool fileIsFile( const char *name )
{
   struct stat info;

   return stat( name, &info ) == 0 && S_ISREG( info.st_mode );
}

// T: a file, not a directory, matches spec, a name that may have the wildcards * and ? in its
// last part; hidden files count
static xBool fileExists( const char *spec )
{
   const char    *pattern = fileLastPart( spec );
   size_t         length = ( size_t )( pattern - spec );
   char          *directory;
   DIR           *dir;
   struct dirent *entry;
   xBool          found = F;

   if( !strpbrk( pattern, "*?" ) )
      return fileIsFile( spec );

   directory = xgrab( length + 2 );
   memcpy( directory, spec, length );
   strcpy( directory + length, IIF( length == 0, ".", "" ) );
   dir = opendir( directory );
   xfree( directory );
   if( !dir )
      return F;

   while( !found && ( entry = readdir( dir ) ) != NULL )
   {
      if( fileWildcard( pattern, entry->d_name ) )
      {
         char *name = fileJoin( spec, length, entry->d_name );

         found = fileIsFile( name );
         xfree( name );
      }
   }

   closedir( dir );

   return found;
}

#endif

// T: a file matches spec in the directory of the first length bytes of directory, its spaces
// around left out; the current directory when it is empty
static xBool fileFind( const char *directory, size_t length, const char *spec )
{
   char *name;
   xBool found;

   while( length > 0 && *directory == ' ' )
   {
      ++directory;
      --length;
   }

   while( length > 0 && directory[ length - 1 ] == ' ' )
      --length;

   name = fileJoin( directory, length, spec );
   found = fileExists( name );
   xfree( name );

   return found;
}

// Open the file of the UTF-8 name with mode ("rb" or "wb"); NULL when it cannot be opened
static FILE *fileOpen( const char *fileName, const char *mode )
{
#if defined( _WIN32 )
   wchar_t  wideMode[ 4 ];
   wchar_t *wideName;
   FILE    *file;
   size_t   i;

   for( i = 0; mode[ i ] && i < 3; ++i )
      wideMode[ i ] = ( wchar_t )mode[ i ];

   wideMode[ i ] = 0;
   wideName = ( wchar_t * )utf8ToUtf16Alloc( fileName, strlen( fileName ), NULL );
   file = _wfopen( wideName, wideMode );
   xfree( wideName );

   return file;
#else
   return fopen( fileName, mode );
#endif
}

/* ---------------------------------------------------------------------------------------------
   File: the numbers of the files of the system
   --------------------------------------------------------------------------------------------- */

static int fileError;   /* the error of DOS of the last function of the files */

// The number of the error of DOS for the error of the last call of the system
static int fileSystemError( void )
{
#if defined( _WIN32 )
   if( _doserrno != 0 )
      return ( int )_doserrno;   /* the errors of Windows are the errors of DOS */
#endif

   switch( errno )
   {
   case ENOENT:
      return 2;    /* file not found */

   case ENOTDIR:
      return 3;    /* path not found */

   case EMFILE:
   case ENFILE:
      return 4;    /* too many files open */

   case EACCES:
   case EPERM:
   case EISDIR:
   case EEXIST:
   case ENOTEMPTY:
      return 5;    /* access denied */

   case EBADF:
      return 6;    /* invalid handle */

   case ENOMEM:
      return 8;    /* insufficient memory */

   case EROFS:
      return 19;   /* write-protected disk */

   case EIO:
      return 30;   /* read fault */

   case EXDEV:
      return 17;   /* not the same device */

   default:
      return 31;   /* general failure */
   }
}

#if defined( _WIN32 )

// The handler of a wrong argument of the C library of Windows that only returns, so that a wrong
// number of a file gives an error instead of the end of the program
static void fileIgnore( const wchar_t *expression, const wchar_t *function, const wchar_t *file, unsigned int line, uintptr_t reserved )
{
   UNUSED( expression );
   UNUSED( function );
   UNUSED( file );
   UNUSED( line );
   UNUSED( reserved );
}

#endif

// Open the file of the UTF-8 name with the access and sharing of mode (FO_…); the number of the
// file, -1 on an error. A directory is not opened
static int fileSystemOpen( const char *fileName, int mode )
{
   int flags = IIF( ( mode & 3 ) == FO_WRITE, FILEIO_WRITE, IIF( ( mode & 3 ) == FO_READWRITE, FILEIO_READWRITE, FILEIO_READ ) );
   int handle;

#if defined( _WIN32 )
   wchar_t *wide = ( wchar_t * )utf8ToUtf16Alloc( fileName, strlen( fileName ), NULL );
   int      share;

   if( ( mode & FO_DENYREAD ) == FO_DENYREAD )
      share = _SH_DENYRD;
   else if( mode & FO_EXCLUSIVE )
      share = _SH_DENYRW;
   else if( mode & FO_DENYWRITE )
      share = _SH_DENYWR;
   else
      share = _SH_DENYNO;   /* FO_COMPAT and FO_DENYNONE */

   _doserrno = 0;
   if( _wsopen_s( &handle, wide, flags | _O_BINARY, share, 0 ) != 0 )
      handle = -1;

   xfree( wide );
#else
   struct stat info;

   do
      handle = open( fileName, flags );
   while( handle < 0 && errno == EINTR );

   if( handle >= 0 && fstat( handle, &info ) == 0 && S_ISDIR( info.st_mode ) )
   {
      close( handle );
      errno = EISDIR;
      handle = -1;
   }
#endif

   return handle;
}

// Read up to bytes bytes of the file handle into buffer; the number read, -1 on an error
static int fileSystemRead( int handle, char *buffer, int bytes )
{
#if defined( _WIN32 )
   _invalid_parameter_handler handler = _set_invalid_parameter_handler( fileIgnore );
   int                        count;

   _doserrno = 0;
   count = _read( handle, buffer, ( unsigned int )bytes );
   _set_invalid_parameter_handler( handler );

   return count;
#else
   ssize_t count;

   do
      count = read( handle, buffer, ( size_t )bytes );
   while( count < 0 && errno == EINTR );

   return ( int )count;
#endif
}

// Move the position of the file handle to offset from whence (SEEK_…); the new position, -1 on
// an error
static int64_t fileSystemSeek( int handle, int64_t offset, int whence )
{
#if defined( _WIN32 )
   _invalid_parameter_handler handler = _set_invalid_parameter_handler( fileIgnore );
   int64_t                    position;

   _doserrno = 0;
   position = _lseeki64( handle, offset, whence );
   _set_invalid_parameter_handler( handler );

   return position;
#else
   return ( int64_t )lseek( handle, ( off_t )offset, whence );
#endif
}

// Close the file handle; 0, -1 on an error
static int fileSystemClose( int handle )
{
#if defined( _WIN32 )
   _invalid_parameter_handler handler = _set_invalid_parameter_handler( fileIgnore );
   int                        result;

   _doserrno = 0;
   result = _close( handle );
   _set_invalid_parameter_handler( handler );

   return result;
#else
   return close( handle );
#endif
}

// Make the file of the UTF-8 name anew, or empty it, for reading and writing, with the attributes
// FC_… (hidden and system only on Windows); the number of the file, -1 on an error
static int fileSystemCreate( const char *fileName, int attributes )
{
   int handle;

#if defined( _WIN32 )
   wchar_t *wide = ( wchar_t * )utf8ToUtf16Alloc( fileName, strlen( fileName ), NULL );
   int      permission = IIF( attributes & FC_READONLY, _S_IREAD, _S_IREAD | _S_IWRITE );

   _doserrno = 0;
   if( _wsopen_s( &handle, wide, _O_CREAT | _O_TRUNC | _O_RDWR | _O_BINARY, _SH_DENYNO, permission ) != 0 )
      handle = -1;
   else if( attributes & ( FC_HIDDEN | FC_SYSTEM ) )
   {
      DWORD now = GetFileAttributesW( wide );

      if( now != INVALID_FILE_ATTRIBUTES )
         SetFileAttributesW( wide, now | IIF( attributes & FC_HIDDEN, FILE_ATTRIBUTE_HIDDEN, 0 ) | IIF( attributes & FC_SYSTEM, FILE_ATTRIBUTE_SYSTEM, 0 ) );
   }

   xfree( wide );
#else
   do
      handle = open( fileName, O_CREAT | O_TRUNC | O_RDWR, IIF( attributes & FC_READONLY, 0444, 0666 ) );
   while( handle < 0 && errno == EINTR );
#endif

   return handle;
}

// Write bytes bytes of buffer at the current position of the file handle; the number written,
// -1 on an error
static int fileSystemWrite( int handle, const char *buffer, int bytes )
{
#if defined( _WIN32 )
   _invalid_parameter_handler handler = _set_invalid_parameter_handler( fileIgnore );
   int                        count;

   _doserrno = 0;
   count = _write( handle, buffer, ( unsigned int )bytes );
   _set_invalid_parameter_handler( handler );

   return count;
#else
   int written = 0;

   while( written < bytes )
   {
      ssize_t count = write( handle, buffer + written, ( size_t )( bytes - written ) );

      if( count < 0 && errno == EINTR )
         continue;

      if( count <= 0 )
         return IIF( written > 0, written, -1 );

      written += ( int )count;
   }

   return written;
#endif
}

/* The operations of fileSystemName() */
#define FILE_ERASE      0   /* delete a file */
#define FILE_DIRCHANGE  1   /* make the directory current */
#define FILE_DIRMAKE    2   /* make a directory */
#define FILE_DIRREMOVE  3   /* delete an empty directory */

// Do operation (FILE_…) on the UTF-8 name; 0, -1 on an error
static int fileSystemName( const char *name, int operation )
{
#if defined( _WIN32 )
   wchar_t *wide = ( wchar_t * )utf8ToUtf16Alloc( name, strlen( name ), NULL );
   int      result;

   _doserrno = 0;
   switch( operation )
   {
   case FILE_ERASE:
      result = _wremove( wide );
      break;

   case FILE_DIRCHANGE:
      result = _wchdir( wide );
      break;

   case FILE_DIRMAKE:
      result = _wmkdir( wide );
      break;

   default:
      result = _wrmdir( wide );
      break;
   }

   xfree( wide );

   return result;
#else
   struct stat info;

   switch( operation )
   {
   case FILE_ERASE:
      if( stat( name, &info ) == 0 && S_ISDIR( info.st_mode ) )
      {
         errno = EISDIR;
         return -1;
      }

      return unlink( name );

   case FILE_DIRCHANGE:
      return chdir( name );

   case FILE_DIRMAKE:
      return mkdir( name, 0777 );

   default:
      return rmdir( name );
   }
#endif
}

// Give the file of the UTF-8 name oldName the name newName, which must not be there; 0, -1 on an
// error
static int fileSystemRename( const char *oldName, const char *newName )
{
#if defined( _WIN32 )
   wchar_t *oldWide = ( wchar_t * )utf8ToUtf16Alloc( oldName, strlen( oldName ), NULL );
   wchar_t *newWide = ( wchar_t * )utf8ToUtf16Alloc( newName, strlen( newName ), NULL );
   int      result;

   _doserrno = 0;
   result = _wrename( oldWide, newWide );
   xfree( oldWide );
   xfree( newWide );

   return result;
#else
   struct stat info;

   if( lstat( newName, &info ) == 0 )
   {
      errno = EEXIST;
      return -1;
   }

   return rename( oldName, newName );
#endif
}

/* ---------------------------------------------------------------------------------------------
   File: Directory()
   --------------------------------------------------------------------------------------------- */

// Add to array a row of Directory(): name, size, the date and the time of the last change, the
// attributes "RHSDA"
static void fileDirectoryRow( ITEM *array, const char *name, int64_t size, const struct tm *changed, const char *attributes )
{
   ITEM *row = ItemArrayNew( 5 );
   char  hours[ 16 ];
   int   date = 0;

   strcpy( hours, "00:00:00" );
   if( changed )
   {
      date = ( changed->tm_year + 1900 ) * 10000 + ( changed->tm_mon + 1 ) * 100 + changed->tm_mday;
      snprintf( hours, sizeof( hours ), "%02d:%02d:%02d", changed->tm_hour, changed->tm_min, changed->tm_sec );
   }

   ArraySetC( row, F_NAME, name );
   ArraySetNInt( row, F_SIZE, size );
   ArraySetD( row, F_DATE, date );
   ArraySetC( row, F_TIME, hours );
   ArraySetC( row, F_ATTR, attributes );
   ArrayAdd( array, row );
   ItemRelease( row );
}

#if defined( _WIN32 )

// Add to array the rows of the entries of the directory of the first length bytes of spec (the
// current one when it is empty) whose names match pattern; directories only with dirs, hidden
// ones only with hidden
static void fileDirectoryRead( ITEM *array, const char *spec, size_t length, const char *pattern, xBool dirs, xBool hidden )
{
   char            *all = fileJoin( spec, length, "*" );
   wchar_t         *wide = ( wchar_t * )utf8ToUtf16Alloc( all, strlen( all ), NULL );
   WIN32_FIND_DATAW data;
   HANDLE           find = FindFirstFileW( wide, &data );

   xfree( wide );
   xfree( all );
   if( find == INVALID_HANDLE_VALUE )
      return;

   do
   {
      DWORD      attributes = data.dwFileAttributes;
      char      *name;
      char       letters[ 6 ];
      int        count = 0;
      FILETIME   local;
      SYSTEMTIME system;
      struct tm  changed;

      if( ( ( attributes & FILE_ATTRIBUTE_DIRECTORY ) && !dirs ) || ( ( attributes & FILE_ATTRIBUTE_HIDDEN ) && !hidden ) )
         continue;

      name = utf16ToUtf8Alloc( ( const uint16_t * )data.cFileName, wcslen( data.cFileName ), NULL );
      if( fileWildcard( pattern, name ) )
      {
         if( attributes & FILE_ATTRIBUTE_READONLY )
            letters[ count++ ] = 'R';
         if( attributes & FILE_ATTRIBUTE_HIDDEN )
            letters[ count++ ] = 'H';
         if( attributes & FILE_ATTRIBUTE_SYSTEM )
            letters[ count++ ] = 'S';
         if( attributes & FILE_ATTRIBUTE_DIRECTORY )
            letters[ count++ ] = 'D';
         if( attributes & FILE_ATTRIBUTE_ARCHIVE )
            letters[ count++ ] = 'A';
         letters[ count ] = '\0';

         memset( &changed, 0, sizeof( changed ) );
         FileTimeToLocalFileTime( &data.ftLastWriteTime, &local );
         FileTimeToSystemTime( &local, &system );
         changed.tm_year = system.wYear - 1900;
         changed.tm_mon = system.wMonth - 1;
         changed.tm_mday = system.wDay;
         changed.tm_hour = system.wHour;
         changed.tm_min = system.wMinute;
         changed.tm_sec = system.wSecond;

         fileDirectoryRow( array, name, ( int64_t )( ( ( uint64_t )data.nFileSizeHigh << 32 ) | data.nFileSizeLow ), &changed, letters );
      }

      xfree( name );
   }
   while( FindNextFileW( find, &data ) );

   FindClose( find );
}

#else

// Add to array the rows of the entries of the directory of the first length bytes of spec (the
// current one when it is empty) whose names match pattern; directories only with dirs, hidden
// ones (a name that begins with a point, but . and ..) only with hidden
static void fileDirectoryRead( ITEM *array, const char *spec, size_t length, const char *pattern, xBool dirs, xBool hidden )
{
   char          *directory = xgrab( length + 2 );
   DIR           *dir;
   struct dirent *entry;

   memcpy( directory, spec, length );
   strcpy( directory + length, IIF( length == 0, ".", "" ) );
   dir = opendir( directory );
   xfree( directory );
   if( !dir )
      return;

   while( ( entry = readdir( dir ) ) != NULL )
   {
      const char *name = entry->d_name;
      xBool       isHidden = IIF( name[ 0 ] == '.' && strcmp( name, "." ) != 0 && strcmp( name, ".." ) != 0, T, F );
      char       *path;
      struct stat info;
      struct tm   changed;
      char        letters[ 4 ];
      int         count = 0;
      xBool       isDir;

      if( ( isHidden && !hidden ) || !fileWildcard( pattern, name ) )
         continue;

      path = fileJoin( spec, length, name );
      if( stat( path, &info ) != 0 && lstat( path, &info ) != 0 )
      {
         xfree( path );
         continue;
      }

      xfree( path );
      isDir = IIF( S_ISDIR( info.st_mode ), T, F );
      if( isDir && !dirs )
         continue;

      if( ( info.st_mode & S_IWUSR ) == 0 )
         letters[ count++ ] = 'R';
      if( isHidden )
         letters[ count++ ] = 'H';
      if( isDir )
         letters[ count++ ] = 'D';
      letters[ count ] = '\0';

      fileDirectoryRow( array, name, IIF( isDir, 0, ( int64_t )info.st_size ), localtime_r( &info.st_mtime, &changed ), letters );
   }

   closedir( dir );
}

#endif

/* ---------------------------------------------------------------------------------------------
   File
   --------------------------------------------------------------------------------------------- */

// The current directory, UTF-8, without the drive and without the separator at its beginning,
// as "harbour\cte"; "" for the root. drive (a letter, "C" or "C:") is a drive of Windows, NULL or
// "" the current one; on other systems it is left out. "" for a drive that is not there. The
// result is valid until the next call of CurDir()
const char *CurDir( const char *drive )
{
   static char *buffer;
   const char  *start;
   char        *result;

#if defined( _WIN32 )
   wchar_t *wide;
   int      number = 0;

   if( drive && *drive )
   {
      char letter = ( char )toupper( ( unsigned char )*drive );

      if( letter < 'A' || letter > 'Z' || ( drive[ 1 ] && ( drive[ 1 ] != ':' || drive[ 2 ] ) ) )
         return "";

      number = letter - 'A' + 1;
   }

   if( ( wide = _wgetdcwd( number, NULL, 0 ) ) == NULL )
      return "";

   result = utf16ToUtf8Alloc( ( const uint16_t * )wide, wcslen( wide ), NULL );
   free( wide );
   start = result;
   if( isalpha( ( unsigned char )start[ 0 ] ) && start[ 1 ] == ':' )
      start += 2;
#else
   UNUSED( drive );

   if( ( result = getcwd( NULL, 0 ) ) == NULL )
      return "";

   start = result;
#endif

   if( fileIsSeparator( *start ) )
      ++start;

   xfree( buffer );
   buffer = xstrdup( start );
#if defined( _WIN32 )
   xfree( result );
#else
   free( result );
#endif

   return buffer;
}

// Do operation (FILE_…) of DirChange(), DirMake() or DirRemove() on the directory; 0, else the
// number of the error of DOS, which FError() tells too
static int fileDirectory( const char *directory, int operation )
{
   if( !directory || !*directory )
      fileError = 3;
   else if( fileSystemName( directory, operation ) != 0 )
      fileError = fileSystemError();
   else
      fileError = 0;

   return fileError;
}

// Make directory (UTF-8) the current one; 0, else the number of the error of DOS, which FError()
// tells too (3 path not found)
int DirChange( const char *directory )
{
   return fileDirectory( directory, FILE_DIRCHANGE );
}

// A new array of the files that match dirSpec (UTF-8; the wildcards * and ? in its last part;
// NULL, "" or "*.*" all of them; without a directory the current one), one row of five columns
// for each: F_NAME, F_SIZE, F_DATE, F_TIME ("hh:mm:ss") and F_ATTR (the letters of "RHSDA").
// attributes (NULL: none) adds "D" the directories (with . and ..) and "H" the hidden files (on
// Linux the names that begin with a point); "S" and "V" are left out. The array, empty when no
// file matches, is freed with ItemRelease()
ITEM *Directory( const char *dirSpec, const char *attributes )
{
   ITEM       *array = ItemArrayNew( 0 );
   const char *pattern;
   xBool       dirs = F;
   xBool       hidden = F;

   dirSpec = IIF( dirSpec, dirSpec, "" );
   pattern = fileLastPart( dirSpec );
   for( ; attributes && *attributes; ++attributes )
   {
      if( *attributes == 'D' || *attributes == 'd' )
         dirs = T;
      else if( *attributes == 'H' || *attributes == 'h' )
         hidden = T;
   }

   fileDirectoryRead( array, dirSpec, ( size_t )( pattern - dirSpec ), IIF( *pattern && strcmp( pattern, "*.*" ) != 0, pattern, "*" ), dirs, hidden );

   return array;
}

// Make a new directory (UTF-8); 0, else the number of the error of DOS, which FError() tells too
// (3 path not found, 5 access denied or it is there)
int DirMake( const char *directory )
{
   return fileDirectory( directory, FILE_DIRMAKE );
}

// Delete an empty directory (UTF-8); 0, else the number of the error of DOS, which FError() tells
// too (3 path not found, 5 access denied or not empty)
int DirRemove( const char *directory )
{
   return fileDirectory( directory, FILE_DIRREMOVE );
}

// Close a file opened with FOpen(); T when it was closed, otherwise FError() tells why
xBool FClose( int handle )
{
   if( fileSystemClose( handle ) != 0 )
   {
      fileError = fileSystemError();
      return F;
   }

   fileError = 0;

   return T;
}

// Make a file (UTF-8 name, without a directory the current one) anew, or empty the one that is
// there, and open it for reading and writing; attributes FC_NORMAL (NIL), FC_READONLY, FC_HIDDEN,
// FC_SYSTEM added together (hidden and system only on Windows). The number of the file, F_ERROR
// (-1) when it cannot be made, FError() tells why
int FCreate( const char *fileName, int attributes )
{
   int handle;

   if( !fileName || !*fileName )
   {
      fileError = 2;
      return F_ERROR;
   }

   handle = fileSystemCreate( fileName, IIF( attributes == NIL, FC_NORMAL, attributes ) );
   if( handle < 0 )
   {
      fileError = fileSystemError();
      return F_ERROR;
   }

   fileError = 0;

   return handle;
}

// Delete a file (UTF-8 name, without a directory from the current one), not a directory; 0, -1
// on an error, which FError() tells
int FErase( const char *fileName )
{
   if( !fileName || !*fileName )
   {
      fileError = 2;
      return -1;
   }

   if( fileSystemName( fileName, FILE_ERASE ) != 0 )
   {
      fileError = fileSystemError();
      return -1;
   }

   fileError = 0;

   return 0;
}

// The number of the error of DOS of the last function of the files (FOpen(), FCreate(), FRead(),
// FWrite(), FSeek(), FClose(), FErase(), FRename(), DirChange(), DirMake(), DirRemove()), 0 when
// it succeeded: 2 file not found, 3 path not found, 4 too many files open, 5 access denied,
// 6 invalid handle, 8 insufficient memory, 17 not the same device, 19 write-protected disk,
// 29 write fault, 30 read fault, 32 sharing violation, 31 another error; on Windows other numbers
// of the system too
int FError( void )
{
   return fileError;
}

// Open a file with mode, an access FO_READ (NIL), FO_WRITE or FO_READWRITE added to a sharing
// FO_COMPAT, FO_EXCLUSIVE, FO_DENYWRITE, FO_DENYREAD or FO_DENYNONE (the sharing only on Windows;
// FO_COMPAT lets others read and write). The number of the file, F_ERROR (-1) when it cannot be
// opened, FError() tells why; a directory cannot be opened
int FOpen( const char *fileName, int mode )
{
   int handle;

   if( !fileName || !*fileName )
   {
      fileError = 2;
      return F_ERROR;
   }

   handle = fileSystemOpen( fileName, IIF( mode == NIL, FO_READ, mode ) );
   if( handle < 0 )
   {
      fileError = fileSystemError();
      return F_ERROR;
   }

   fileError = 0;

   return handle;
}

// Read up to bytes bytes from the current position of the file into buffer, which has room for
// them; no zero is put after them. The number of the bytes read, less than bytes at the end of
// the file, 0 on an error, which FError() tells
int FRead( int handle, char *buffer, int bytes )
{
   int count;

   if( !buffer || bytes <= 0 )
   {
      fileError = 0;
      return 0;
   }

   count = fileSystemRead( handle, buffer, bytes );
   if( count < 0 )
   {
      fileError = fileSystemError();
      return 0;
   }

   fileError = 0;

   return count;
}

// Give the file oldFile the name newFile (UTF-8 names, without a directory in the current one;
// to another directory of the same disk too); a file newFile must not be there. 0, -1 on an
// error, which FError() tells (5 access denied or newFile is there)
int FRename( const char *oldFile, const char *newFile )
{
   if( !oldFile || !*oldFile || !newFile || !*newFile )
   {
      fileError = 2;
      return -1;
   }

   if( fileSystemRename( oldFile, newFile ) != 0 )
   {
      fileError = fileSystemError();
      return -1;
   }

   fileError = 0;

   return 0;
}

// Move the position of the file by offset from origin, FS_SET (NIL) the beginning, FS_RELATIVE
// the current position or FS_END the end; the position stays between the beginning and the end
// of the file. The new position from the beginning, -1 on an error, which FError() tells
int64_t FSeek( int handle, int64_t offset, int origin )
{
   int64_t current = fileSystemSeek( handle, 0, SEEK_CUR );
   int64_t size;
   int64_t base;
   int64_t position;

   if( current < 0 || ( size = fileSystemSeek( handle, 0, SEEK_END ) ) < 0 )
   {
      fileError = fileSystemError();
      return -1;
   }

   base = IIF( origin == FS_RELATIVE, current, IIF( origin == FS_END, size, 0 ) );
   if( offset < -base )
      position = 0;
   else if( offset > size - base )
      position = size;
   else
      position = base + offset;

   if( fileSystemSeek( handle, position, SEEK_SET ) < 0 )
   {
      fileError = fileSystemError();
      return -1;
   }

   fileError = 0;

   return position;
}

// Write bytes bytes of buffer (NIL: up to its zero) at the current position of the file. The
// number of the bytes written, less than bytes on an error (a full disk too), which FError()
// tells
int FWrite( int handle, const char *buffer, int bytes )
{
   int count;

   if( bytes == NIL )
      bytes = IIF( buffer, ( int )MIN( strlen( buffer ), ( size_t )INT_MAX ), 0 );

   if( !buffer || bytes <= 0 )
   {
      fileError = 0;
      return 0;
   }

   count = fileSystemWrite( handle, buffer, bytes );
   if( count < 0 )
   {
      fileError = fileSystemError();
      return 0;
   }

   fileError = IIF( count < bytes, 29, 0 );   /* 29 write fault, as a full disk */

   return count;
}

// T: a file matches fileSpec, which may have the wildcards * and ? in its last part; hidden files
// count, directories do not. A fileSpec with a directory is looked for only there; one without
// is looked for in the directory of Set( _SET_DEFAULT ) (the current one when it is empty), then
// in each directory of Set( _SET_PATH ), separated by ; or ,
xBool File( const char *fileSpec )
{
   char       *defaultPath;
   char       *path;
   const char *next;
   xBool       found;

   if( !fileSpec || !*fileSpec )
      return F;

   if( fileHasPath( fileSpec ) )
      return fileExists( fileSpec );

   defaultPath = xstrdup( SetC( _SET_DEFAULT, NULL ) );
   path = xstrdup( SetC( _SET_PATH, NULL ) );
   found = fileFind( defaultPath, strlen( defaultPath ), fileSpec );
   for( next = path; !found && *next; )
   {
      size_t length = strcspn( next, ";," );

      if( strspn( next, " " ) < length )
         found = fileFind( next, length, fileSpec );

      next += length + IIF( next[ length ], 1, 0 );
   }

   xfree( defaultPath );
   xfree( path );

   return found;
}

// The contents of a text file; a Ctrl+Z at the end of the file is left out; "" when the file
// cannot be opened or read. A zero byte in the file ends the text. The result is valid until
// the next call of MemoRead()
const char *MemoRead( const char *fileName )
{
   static char *buffer;
   FILE        *file;
   char        *result;
   size_t       capacity = FILE_CHUNK;
   size_t       size = 0;
   size_t       count;
   xBool        failed;

   if( !fileName || !*fileName || ( file = fileOpen( fileName, "rb" ) ) == NULL )
      return "";

   result = xgrab( capacity );
   while( ( count = fread( result + size, 1, capacity - size - 1, file ) ) > 0 )
   {
      size += count;
      if( size == capacity - 1 )
      {
         capacity *= 2;
         result = xrealloc( result, capacity );
      }
   }

   failed = ferror( file ) != 0;
   fclose( file );
   if( failed )
   {
      xfree( result );
      return "";
   }

   if( size > 0 && result[ size - 1 ] == FILE_EOF )
      --size;

   result[ size ] = '\0';
   xfree( buffer );
   buffer = result;

   return buffer;
}

// Write text to a file, which is made anew or overwritten, without a Ctrl+Z at the end; T when
// the whole text was written
xBool MemoWrit( const char *fileName, const char *text )
{
   FILE  *file;
   size_t length;
   xBool  written;

   if( !fileName || !*fileName || ( file = fileOpen( fileName, "wb" ) ) == NULL )
      return F;

   text = IIF( text, text, "" );
   length = strlen( text );
   written = fwrite( text, 1, length, file ) == length;
   if( fclose( file ) != 0 )
      written = F;

   return written;
}
