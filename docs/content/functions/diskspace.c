/*
 * $DOC$
 * $NAME$
 * DiskSpace
 *
 * $ONELINER$
 * Get the free space of a disk
 *
 * $SYNTAX$
 * int64_t DiskSpace( int drive );
 *
 * $ARGUMENTS$
 * `drive` - On Windows the number of the drive: 1 is A:, 2 is B:, 3 is C: and so on. 0 or `NIL` is the current drive. Other systems ignore it.
 *
 * $RETURNS$
 * The free space in bytes. 0 when the disk is not there.
 *
 * $DESCRIPTION$
 * Check the space before writing a large file. On Linux and macOS the disk is the one that holds the current directory. After a result of 0 `FError()` gives the reason, so a full disk can be told from a missing one.
 *
 * $SEEALSO$
 * DiskName, DiskChange, FError
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <inttypes.h>
#include <stdio.h>

int main( void )
{
   int64_t bytes = DiskSpace( NIL );

   printf( "Free: %" PRId64 " MB\n", bytes / ( 1024 * 1024 ) );
   return 0;
}
