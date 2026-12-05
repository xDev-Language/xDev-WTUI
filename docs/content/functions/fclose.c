/*
 * $DOC$
 * $NAME$
 * FClose
 *
 * $ONELINER$
 * Close a binary file handle
 *
 * $SYNTAX$
 * xBool FClose( int handle );
 *
 * $ARGUMENTS$
 * `handle` - File handle returned by `FOpen()`.
 *
 * $RETURNS$
 * `T` when the handle is closed, or `F` on failure. Use `FError()` to inspect the error.
 *
 * $DESCRIPTION$
 * Close the handle when you finish reading or seeking. A successful close clears the stored file error.
 *
 * $SEEALSO$
 * FOpen, FError, FRead, FSeek
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-wtui-fileio.h"

int main( void )
{
   int handle = FOpen( "README.md", FO_READ );

   if( handle == F_ERROR )
      return 1;

   return FClose( handle ) ? 0 : 1;
}
