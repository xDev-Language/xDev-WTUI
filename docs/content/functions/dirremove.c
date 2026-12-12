/*
 * $DOC$
 * $NAME$
 * DirRemove
 *
 * $ONELINER$
 * Delete an empty directory
 *
 * $SYNTAX$
 * int DirRemove( const char *directory );
 *
 * $ARGUMENTS$
 * `directory` - Path to the directory, UTF-8.
 *
 * $RETURNS$
 * 0 when the directory was deleted, otherwise the number of the error: 3 for a path that is not there, 5 for access denied or a directory that is not empty.
 *
 * $DESCRIPTION$
 * Only an empty directory can be deleted. Delete its files with `FErase()` first. The error number is the same one that `FError()` returns afterwards.
 *
 * $SEEALSO$
 * DirMake, DirChange, FErase, FError
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   int error = DirRemove( "backup" );

   if( error != 0 )
      printf( "Not deleted, error %d\n", error );

   return 0;
}
