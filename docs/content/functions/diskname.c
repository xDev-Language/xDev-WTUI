/*
 * $DOC$
 * $NAME$
 * DiskName
 *
 * $ONELINER$
 * Get the letter of the current drive
 *
 * $SYNTAX$
 * const char *DiskName( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The letter of the current drive of Windows, such as `"C"`, without a colon. An empty string on Linux and macOS, which have no drives.
 *
 * $DESCRIPTION$
 * Together with `CurDir()` it gives the full path of the current directory.
 *
 * $SEEALSO$
 * DiskChange, DiskSpace, CurDir
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *drive = DiskName();

   if( *drive )
      printf( "%s:\\%s\n", drive, CurDir( NULL ) );
   else
      printf( "/%s\n", CurDir( NULL ) );

   return 0;
}
