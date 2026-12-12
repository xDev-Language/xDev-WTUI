/*
 * $DOC$
 * $NAME$
 * DiskChange
 *
 * $ONELINER$
 * Change the current drive
 *
 * $SYNTAX$
 * xBool DiskChange( const char *drive );
 *
 * $ARGUMENTS$
 * `drive` - A drive letter, `"D"` or `"D:"`, in either case.
 *
 * $RETURNS$
 * T when the drive was changed, F otherwise.
 *
 * $DESCRIPTION$
 * Make a drive of Windows the current one. Each drive keeps its own current directory, which `CurDir()` returns. Linux and macOS have no drives, so there the result is always F.
 *
 * $SEEALSO$
 * DiskName, DiskSpace, CurDir, DirChange
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   if( DiskChange( "D:" ) )
      printf( "Now on drive %s\n", DiskName() );
   else
      printf( "Drive D: is not available\n" );

   return 0;
}
