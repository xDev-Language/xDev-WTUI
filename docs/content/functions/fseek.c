/*
 * $DOC$
 * $NAME$
 * FSeek
 *
 * $ONELINER$
 * Move the position of an open binary file
 *
 * $SYNTAX$
 * int64_t FSeek( int handle, int64_t offset, int origin );
 *
 * $ARGUMENTS$
 * `handle` - File handle returned by `FOpen()`.
 * `offset` - Signed byte displacement from `origin`.
 * `origin` - `FS_SET` or `NIL` for the beginning, `FS_RELATIVE` for the current position, or `FS_END` for the end.
 *
 * $RETURNS$
 * The new zero-based byte position, or -1 on failure. Use `FError()` to read the error.
 *
 * $DESCRIPTION$
 * A seek before the beginning stops at byte 0. A seek past the end stops at the file size. To read the file size, seek to `FS_END` with offset 0. This also moves the current position.
 *
 * $SEEALSO$
 * FOpen, FRead, FError, FClose
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-wtui-fileio.h"

#include <inttypes.h>
#include <stdio.h>

int main( void )
{
   int handle = FOpen( "README.md", FO_READ );

   if( handle == F_ERROR )
      return 1;

   int64_t size = FSeek( handle, 0, FS_END );
   xBool closed = FClose( handle );

   if( size < 0 || !closed )
      return 1;

   printf( "%" PRId64 " bytes\n", size );
   return 0;
}
