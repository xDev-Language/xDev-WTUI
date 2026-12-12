/*
 * $DOC$
 * $NAME$
 * DirMake
 *
 * $ONELINER$
 * Create a directory
 *
 * $SYNTAX$
 * int DirMake( const char *directory );
 *
 * $ARGUMENTS$
 * `directory` - Path to the new directory, UTF-8.
 *
 * $RETURNS$
 * 0 when the directory was created, otherwise the number of the error: 3 for a path that is not there, 5 for access denied or a directory that already exists.
 *
 * $DESCRIPTION$
 * Make one new directory. The directory above it must exist: a path of several new levels is made one level at a time. The error number is the same one that `FError()` returns afterwards.
 *
 * $SEEALSO$
 * DirRemove, DirChange, CurDir, FError
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   int error = DirMake( "backup" );

   if( error != 0 )
      printf( "Not created, error %d\n", error );

   return 0;
}
