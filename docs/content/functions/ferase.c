/*
 * $DOC$
 * $NAME$
 * FErase
 *
 * $ONELINER$
 * Delete a file
 *
 * $SYNTAX$
 * int FErase( const char *fileName );
 *
 * $ARGUMENTS$
 * `fileName` - Path to the file, UTF-8. A name without a directory is in the current directory.
 *
 * $RETURNS$
 * 0 when the file was deleted, -1 on an error.
 *
 * $DESCRIPTION$
 * Delete one file. Wildcards are not expanded, and a directory is not deleted: use `DirRemove()` for it. Close the file first. After -1 `FError()` gives the reason, such as 2 for a file that is not there or 5 for access denied.
 *
 * $SEEALSO$
 * FRename, FCreate, File, FError, DirRemove
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   if( FErase( "notes.bak" ) == 0 )
      printf( "Deleted\n" );
   else
      printf( "Not deleted, error %d\n", FError() );

   return 0;
}
