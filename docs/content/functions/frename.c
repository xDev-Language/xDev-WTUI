/*
 * $DOC$
 * $NAME$
 * FRename
 *
 * $ONELINER$
 * Change the name of a file
 *
 * $SYNTAX$
 * int FRename( const char *oldFile, const char *newFile );
 *
 * $ARGUMENTS$
 * `oldFile` - Path to the existing file, UTF-8.
 * `newFile` - The new path. A file of this name must not exist.
 *
 * $RETURNS$
 * 0 when the file was renamed, -1 on an error.
 *
 * $DESCRIPTION$
 * Give a file a new name. With a directory in `newFile` the file moves there, as long as it stays on the same disk. A name without a directory is in the current directory. After -1 `FError()` gives the reason, such as 5 when `newFile` already exists.
 *
 * $SEEALSO$
 * FErase, File, FError
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   /* Keep the previous version before a new one is written */
   FErase( "notes.bak" );

   if( FRename( "notes.txt", "notes.bak" ) != 0 )
      printf( "Not renamed, error %d\n", FError() );

   return 0;
}
