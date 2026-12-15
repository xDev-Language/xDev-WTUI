/*
 * $DOC$
 * $NAME$
 * Directory
 *
 * $ONELINER$
 * Create an array of the files in a directory
 *
 * $SYNTAX$
 * ITEM *Directory( const char *dirSpec, const char *attributes );
 *
 * $ARGUMENTS$
 * `dirSpec`    - Path with the wildcards `*` and `?` in its last part, UTF-8. `NULL`, `""` or `"*.*"` is every file. Without a directory the current one is read.
 * `attributes` - Letters that add entries to the list: `D` the directories, `H` the hidden files, `S` the system files on Windows. `NULL` adds none.
 *
 * $RETURNS$
 * A new array with one row for each file, empty when no file matches. Release it with `ItemRelease()`.
 *
 * $DESCRIPTION$
 * Each row is an array of five columns, named in xdev-fileio.h: `F_NAME` the name, `F_SIZE` the size in bytes, `F_DATE` the date of the last change, `F_TIME` its time as `hh:mm:ss`, and `F_ATTR` the attributes as letters of `RHSDA`: read only, hidden, system, directory, archive.
 *
 * With `D` the list also holds the entries `.` and `..`. On Linux and macOS a hidden file is one whose name begins with a point. The rows come in the order of the file system, so sort them when the order matters.
 *
 * $SEEALSO$
 * File, CurDir, ASort, ArrayLen, ItemRelease
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-fileio.h"

#include <inttypes.h>
#include <stdio.h>

int main( void )
{
   ITEM *files = Directory( "*.c", NULL );

   for( int64_t i = 1; i <= ArrayLen( files ); ++i )
   {
      const ITEM *row = ArrayGetItemPtr( files, ( size_t )i );

      printf( "%-24s %10" PRId64 "  %s\n", ArrayGetCPtr( row, F_NAME ), ArrayGetNInt( row, F_SIZE ), ArrayGetCPtr( row, F_TIME ) );
   }

   ItemRelease( files );
   return 0;
}
