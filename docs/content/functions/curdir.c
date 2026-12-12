/*
 * $DOC$
 * $NAME$
 * CurDir
 *
 * $ONELINER$
 * Get the current directory
 *
 * $SYNTAX$
 * const char *CurDir( const char *drive );
 *
 * $ARGUMENTS$
 * `drive` - On Windows a drive letter, `"C"` or `"C:"`. `NULL` or `""` is the current drive. Other systems ignore it.
 *
 * $RETURNS$
 * The directory as UTF-8 text, an empty string for the root. The result remains valid until the next `CurDir()` call.
 *
 * $DESCRIPTION$
 * The path comes without the drive and without the separator at its beginning, as in xBase. It is `apps\projects` on Windows and `home/user/projects` on other systems. For a full path put the drive of `DiskName()` and a separator in front. A drive that does not exist gives an empty string.
 *
 * $SEEALSO$
 * DirChange, DiskName, DiskChange
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Current directory: %s\n", CurDir( NULL ) );
   return 0;
}
