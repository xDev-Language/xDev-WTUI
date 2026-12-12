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

   #define FILEIO_READ      _O_RDONLY
   #define FILEIO_WRITE     _O_WRONLY
   #define FILEIO_READWRITE _O_RDWR
#else
   #define _POSIX_C_SOURCE   200809L
   #define _FILE_OFFSET_BITS 64
   #include <dirent.h>
   #include <fcntl.h>
   #include <sys/stat.h>
   #include <sys/statvfs.h>
   #include <unistd.h>

   #define FILEIO_READ      O_RDONLY
   #define FILEIO_WRITE     O_WRONLY
   #define FILEIO_READWRITE O_RDWR
#endif

#include <errno.h>

#include "xdev-wtui-internal.h"
#include "xdev-fileio.h"

#define FILE_EOF   0x1A
#define FILE_CHUNK 65536

#if defined( _WIN32 )
   #define FILE_SEPARATOR '\\'
#else
   #define FILE_SEPARATOR '/'
#endif

static xBool fileIsSeparator( char character )
{
#if defined( _WIN32 )
   return character == '/' || character == '\\' || character == ':';
#else
   return character == '/';
#endif
}

static xBool fileHasPath( const char *name )
{
   for( ; *name; ++name )
   {
      if( fileIsSeparator( *name ) )
         return T;
   }

   return F;
}

static char *fileJoin( const char *directory, size_t length, const char *name )
{
   size_t nameLength = strlen( name );
   char  *result     = xgrab( length + nameLength + 2 );

   memcpy( result, directory, length );
   if( length > 0 && !fileIsSeparator( directory[ length - 1 ] ) )
      result[ length++ ] = FILE_SEPARATOR;

   memcpy( result + length, name, nameLength + 1 );

   return result;
}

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

static xBool fileSame( const char **pattern, const char **name )
{
   uint32_t wanted = fileChar( pattern );
   uint32_t found  = fileChar( name );

   return wanted == '?' || wanted == found;
}

static xBool fileWildcard( const char *pattern, const char *name )
{
   const char *star  = NULL;
   const char *retry = NULL;

   while( *name )
   {
      const char *patternNext = pattern;
      const char *nameNext    = name;

      if( *pattern == '*' )
      {
         star  = ++pattern;
         retry = name;
      }
      else if( *pattern && fileSame( &patternNext, &nameNext ) )
      {
         pattern = patternNext;
         name    = nameNext;
      }
      else if( star )
      {
         fileChar( &retry );
         pattern = star;
         name    = retry;
      }
      else
         return F;
   }

   while( *pattern == '*' )
      ++pattern;

   return *pattern == '\0';
}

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

static xBool fileIsFile( const char *name )
{
   wchar_t *wide       = ( wchar_t * )utf8ToUtf16Alloc( name, strlen( name ), NULL );
   DWORD    attributes = GetFileAttributesW( wide );

   xfree( wide );

   return attributes != INVALID_FILE_ATTRIBUTES && ( attributes & FILE_ATTRIBUTE_DIRECTORY ) == 0;
}

static xBool fileExists( const char *spec )
{
   const char      *pattern = fileLastPart( spec );
   size_t           length  = ( size_t )( pattern - spec );
   char            *all;
   wchar_t         *wide;
   HANDLE           find;
   WIN32_FIND_DATAW data;
   xBool            found = F;

   if( !strpbrk( pattern, "*?" ) )
      return fileIsFile( spec );

   pattern = IIF( strcmp( pattern, "*.*" ) == 0, "*", pattern );
   all     = fileJoin( spec, length, "*" );
   wide    = ( wchar_t * )utf8ToUtf16Alloc( all, strlen( all ), NULL );
   find    = FindFirstFileW( wide, &data );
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
   } while( !found && FindNextFileW( find, &data ) );

   FindClose( find );

   return found;
}

#else

static xBool fileIsFile( const char *name )
{
   struct stat info;

   return stat( name, &info ) == 0 && S_ISREG( info.st_mode );
}

static xBool fileExists( const char *spec )
{
   const char    *pattern = fileLastPart( spec );
   size_t         length  = ( size_t )( pattern - spec );
   char          *directory;
   DIR           *dir;
   struct dirent *entry;
   xBool          found = F;

   if( !strpbrk( pattern, "*?" ) )
      return fileIsFile( spec );

   pattern   = IIF( strcmp( pattern, "*.*" ) == 0, "*", pattern );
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

   name  = fileJoin( directory, length, spec );
   found = fileExists( name );
   xfree( name );

   return found;
}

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
   wideName      = ( wchar_t * )utf8ToUtf16Alloc( fileName, strlen( fileName ), NULL );
   file          = _wfopen( wideName, wideMode );
   xfree( wideName );

   return file;
#else
   return fopen( fileName, mode );
#endif
}

static int fileError;

static int fileSystemError( void )
{
#if defined( _WIN32 )
   switch( _doserrno )
   {
   case 0:
      break;

   case 80:
   case 145:
   case 183:
      return 5;

   default:
      return ( int )_doserrno;
   }
#endif

   switch( errno )
   {
   case ENOENT:
      return 2;

   case ENOTDIR:
      return 3;

   case EMFILE:
   case ENFILE:
      return 4;

   case EACCES:
   case EPERM:
   case EISDIR:
   case EEXIST:
   case ENOTEMPTY:
      return 5;

   case EBADF:
      return 6;

   case ENOMEM:
      return 8;

   case EROFS:
      return 19;

   case EIO:
      return 30;

   case EXDEV:
      return 17;

   default:
      return 31;
   }
}

#if defined( _WIN32 )

static void fileIgnore( const wchar_t *expression, const wchar_t *function, const wchar_t *file, unsigned int line, uintptr_t reserved )
{
   UNUSED( expression );
   UNUSED( function );
   UNUSED( file );
   UNUSED( line );
   UNUSED( reserved );
}

#endif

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
      share = _SH_DENYNO;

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
      errno  = EISDIR;
      handle = -1;
   }
#endif

   return handle;
}

static int fileSystemRead( int handle, char *buffer, int bytes )
{
#if defined( _WIN32 )
   _invalid_parameter_handler handler = _set_invalid_parameter_handler( fileIgnore );
   int                        count;

   _doserrno = 0;
   count     = _read( handle, buffer, ( unsigned int )bytes );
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

static int64_t fileSystemSeek( int handle, int64_t offset, int whence )
{
#if defined( _WIN32 )
   _invalid_parameter_handler handler = _set_invalid_parameter_handler( fileIgnore );
   int64_t                    position;

   _doserrno = 0;
   position  = _lseeki64( handle, offset, whence );
   _set_invalid_parameter_handler( handler );

   return position;
#else
   return ( int64_t )lseek( handle, ( off_t )offset, whence );
#endif
}

static int fileSystemClose( int handle )
{
#if defined( _WIN32 )
   _invalid_parameter_handler handler = _set_invalid_parameter_handler( fileIgnore );
   int                        result;

   _doserrno = 0;
   result    = _close( handle );
   _set_invalid_parameter_handler( handler );

   return result;
#else
   return close( handle );
#endif
}

static int fileSystemCreate( const char *fileName, int attributes )
{
   int handle;

#if defined( _WIN32 )
   wchar_t *wide       = ( wchar_t * )utf8ToUtf16Alloc( fileName, strlen( fileName ), NULL );
   int      permission = IIF( attributes & FC_READONLY, _S_IREAD, _S_IREAD | _S_IWRITE );

   _doserrno = 0;
   if( _wsopen_s( &handle, wide, _O_CREAT | _O_TRUNC | _O_RDWR | _O_BINARY, _SH_DENYNO, permission ) != 0 )
      handle = -1;
   else if( attributes & ( FC_HIDDEN | FC_SYSTEM ) )
   {
      DWORD now = GetFileAttributesW( wide );

      if( now != INVALID_FILE_ATTRIBUTES )
         SetFileAttributesW( wide, now | IIF( attributes & FC_HIDDEN, FILE_ATTRIBUTE_HIDDEN, 0 ) |
                                      IIF( attributes & FC_SYSTEM, FILE_ATTRIBUTE_SYSTEM, 0 ) );
   }

   xfree( wide );
#else
   do
      handle = open( fileName, O_CREAT | O_TRUNC | O_RDWR, IIF( attributes & FC_READONLY, 0444, 0666 ) );
   while( handle < 0 && errno == EINTR );
#endif

   return handle;
}

static int fileSystemWrite( int handle, const char *buffer, int bytes )
{
#if defined( _WIN32 )
   _invalid_parameter_handler handler = _set_invalid_parameter_handler( fileIgnore );
   int                        count;

   _doserrno = 0;
   count     = _write( handle, buffer, ( unsigned int )bytes );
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

#define FILE_ERASE     0
#define FILE_DIRCHANGE 1
#define FILE_DIRMAKE   2
#define FILE_DIRREMOVE 3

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

static int fileSystemRename( const char *oldName, const char *newName )
{
#if defined( _WIN32 )
   wchar_t *oldWide = ( wchar_t * )utf8ToUtf16Alloc( oldName, strlen( oldName ), NULL );
   wchar_t *newWide = ( wchar_t * )utf8ToUtf16Alloc( newName, strlen( newName ), NULL );
   int      result;

   _doserrno = 0;
   result    = _wrename( oldWide, newWide );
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

static void fileDirectoryRow( ITEM *array, const char *name, int64_t size, const struct tm *changed, const char *attributes )
{
   ITEM *row = ItemArrayNew( 5 );
   char  hours[ 40 ];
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

static void fileDirectoryRead( ITEM *array, const char *spec, size_t length, const char *pattern, xBool dirs, xBool hidden, xBool systems )
{
   char            *all  = fileJoin( spec, length, "*" );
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

      if( ( ( attributes & FILE_ATTRIBUTE_DIRECTORY ) && !dirs ) || ( ( attributes & FILE_ATTRIBUTE_HIDDEN ) && !hidden ) ||
          ( ( attributes & FILE_ATTRIBUTE_SYSTEM ) && !systems ) )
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
         changed.tm_mon  = system.wMonth - 1;
         changed.tm_mday = system.wDay;
         changed.tm_hour = system.wHour;
         changed.tm_min  = system.wMinute;
         changed.tm_sec  = system.wSecond;

         fileDirectoryRow( array, name, ( int64_t )( ( ( uint64_t )data.nFileSizeHigh << 32 ) | data.nFileSizeLow ), &changed, letters );
      }

      xfree( name );
   } while( FindNextFileW( find, &data ) );

   FindClose( find );
}

#else

static void fileDirectoryRead( ITEM *array, const char *spec, size_t length, const char *pattern, xBool dirs, xBool hidden, xBool systems )
{
   char          *directory = xgrab( length + 2 );
   DIR           *dir;
   struct dirent *entry;

   UNUSED( systems );
   memcpy( directory, spec, length );
   strcpy( directory + length, IIF( length == 0, ".", "" ) );
   dir = opendir( directory );
   xfree( directory );
   if( !dir )
      return;

   while( ( entry = readdir( dir ) ) != NULL )
   {
      const char *name     = entry->d_name;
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

xBool DiskChange( const char *drive )
{
#if defined( _WIN32 )
   char letter;

   if( !drive || !*drive || ( drive[ 1 ] && ( drive[ 1 ] != ':' || drive[ 2 ] ) ) )
      return F;

   letter = ( char )toupper( ( unsigned char )*drive );
   if( letter < 'A' || letter > 'Z' )
      return F;

   return IIF( _chdrive( letter - 'A' + 1 ) == 0, T, F );
#else
   UNUSED( drive );

   return F;
#endif
}

const char *DiskName( void )
{
#if defined( _WIN32 )
   static char name[ 2 ];
   int         number = _getdrive();

   if( number < 1 || number > 26 )
      return "";

   name[ 0 ] = ( char )( 'A' + number - 1 );
   name[ 1 ] = '\0';

   return name;
#else
   return "";
#endif
}

int64_t DiskSpace( int drive )
{
#if defined( _WIN32 )
   wchar_t        root[ 4 ] = { L'A', L':', L'\\', 0 };
   ULARGE_INTEGER space;

   _doserrno = 0;
   if( drive != NIL && drive > 0 )
   {
      if( drive > 26 )
      {
         fileError = 15;
         return 0;
      }

      root[ 0 ] = ( wchar_t )( L'A' + drive - 1 );
   }

   if( !GetDiskFreeSpaceExW( IIF( drive != NIL && drive > 0, root, NULL ), &space, NULL, NULL ) )
   {
      fileError = ( int )GetLastError();
      return 0;
   }

   fileError = 0;

   return ( int64_t )space.QuadPart;
#else
   struct statvfs info;

   UNUSED( drive );
   if( statvfs( ".", &info ) != 0 )
   {
      fileError = fileSystemError();
      return 0;
   }

   fileError = 0;

   return ( int64_t )info.f_bavail * ( int64_t )info.f_frsize;
#endif
}

int DirChange( const char *directory )
{
   return fileDirectory( directory, FILE_DIRCHANGE );
}

ITEM *Directory( const char *dirSpec, const char *attributes )
{
   ITEM       *array = ItemArrayNew( 0 );
   const char *pattern;
   xBool       dirs    = F;
   xBool       hidden  = F;
   xBool       systems = F;

   dirSpec = IIF( dirSpec, dirSpec, "" );
   pattern = fileLastPart( dirSpec );
   for( ; attributes && *attributes; ++attributes )
   {
      if( *attributes == 'D' || *attributes == 'd' )
         dirs = T;
      else if( *attributes == 'H' || *attributes == 'h' )
         hidden = T;
      else if( *attributes == 'S' || *attributes == 's' )
         systems = T;
   }

   fileDirectoryRead( array, dirSpec, ( size_t )( pattern - dirSpec ), IIF( *pattern && strcmp( pattern, "*.*" ) != 0, pattern, "*" ), dirs,
                      hidden, systems );

   return array;
}

int DirMake( const char *directory )
{
   return fileDirectory( directory, FILE_DIRMAKE );
}

int DirRemove( const char *directory )
{
   return fileDirectory( directory, FILE_DIRREMOVE );
}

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

int FError( void )
{
   return fileError;
}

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

const char *FReadStr( int handle, int bytes )
{
   static char *buffer;
   char        *result;
   char        *zero;
   int          count;

   if( bytes <= 0 )
   {
      fileError = 0;
      return "";
   }

   result = xgrab( ( size_t )bytes + 1 );
   count  = fileSystemRead( handle, result, bytes );
   if( count < 0 )
   {
      fileError = fileSystemError();
      xfree( result );
      return "";
   }

   fileError       = 0;
   result[ count ] = '\0';
   if( ( zero = memchr( result, 0, ( size_t )count ) ) != NULL && zero - result + 1 < count )
      fileSystemSeek( handle, ( int64_t )( zero - result + 1 - count ), SEEK_CUR );

   xfree( buffer );
   buffer = result;

   return buffer;
}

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

int64_t FSeek( int handle, int64_t offset, int origin )
{
   int64_t current = fileSystemSeek( handle, 0, SEEK_CUR );
   int64_t base    = 0;
   int64_t position;

   if( current < 0 )
   {
      fileError = fileSystemError();
      return -1;
   }

   if( origin == FS_RELATIVE )
      base = current;
   else if( origin == FS_END && ( base = fileSystemSeek( handle, 0, SEEK_END ) ) < 0 )
   {
      fileError = fileSystemError();
      fileSystemSeek( handle, current, SEEK_SET );
      return -1;
   }

   if( offset < -base || offset > INT64_MAX - base )
   {
      fileSystemSeek( handle, current, SEEK_SET );
      fileError = 25;
      return current;
   }

   position = base + offset;
   if( fileSystemSeek( handle, position, SEEK_SET ) < 0 )
   {
      fileError = fileSystemError();
      fileSystemSeek( handle, current, SEEK_SET );
      return -1;
   }

   fileError = 0;

   return position;
}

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

   fileError = IIF( count < bytes, 29, 0 );

   return count;
}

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
   path        = xstrdup( SetC( _SET_PATH, NULL ) );
   found       = fileFind( defaultPath, strlen( defaultPath ), fileSpec );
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

const char *MemoRead( const char *fileName )
{
   static char *buffer;
   FILE        *file;
   char        *result;
   size_t       capacity = FILE_CHUNK;
   size_t       size     = 0;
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

xBool MemoWrit( const char *fileName, const char *text )
{
   FILE  *file;
   size_t length;
   xBool  written;

   if( !fileName || !*fileName || ( file = fileOpen( fileName, "wb" ) ) == NULL )
      return F;

   text    = IIF( text, text, "" );
   length  = strlen( text );
   written = fwrite( text, 1, length, file ) == length;
   if( fclose( file ) != 0 )
      written = F;

   return written;
}
