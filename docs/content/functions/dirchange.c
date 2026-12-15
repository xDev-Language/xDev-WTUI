/*
 * $DOC$
 * $NAME$
 * DirChange
 *
 * $ONELINER$
 * Change the current directory
 *
 * $SYNTAX$
 * int DirChange( const char *directory );
 *
 * $ARGUMENTS$
 * `directory` - Path to the directory, UTF-8.
 *
 * $RETURNS$
 * 0 when the directory was changed, otherwise the number of the error, for example 3 for a path that is not there.
 *
 * $DESCRIPTION$
 * Make a directory the current one for the whole program: file names without a directory are looked for there from now on. The error number is the same one that `FError()` returns afterwards.
 *
 * $SEEALSO$
 * CurDir, DirMake, DirRemove, DiskChange, FError
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   int error = DirChange( "docs" );

   if( error == 0 )
      printf( "Now in: %s\n", CurDir( NULL ) );
   else
      printf( "Not changed, error %d\n", error );

   return 0;
}
