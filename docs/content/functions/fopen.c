/*
 * $DOC$
 * $NAME$
 * FOpen
 *
 * $ONELINER$
 * Open an existing file in binary mode
 *
 * $SYNTAX$
 * int FOpen( const char *fileName, int mode );
 *
 * $ARGUMENTS$
 * `fileName` - Path to the file, with its extension when applicable.
 * `mode`     - Access mode from xdev-wtui-fileio.h. `NIL` uses `FO_READ`. On Windows, add a sharing mode when needed.
 *
 * $RETURNS$
 * A file handle, or `F_ERROR` (-1) if the file could not be opened.
 *
 * $DESCRIPTION$
 * Choose `FO_READ`, `FO_WRITE`, or `FO_READWRITE`. Windows also supports `FO_EXCLUSIVE`, `FO_DENYWRITE`, `FO_DENYREAD`, and `FO_DENYNONE`. A write mode opens an existing file. Close the handle with `FClose()` and use `FError()` to inspect an open failure.
 *
 * $SEEALSO$
 * FClose, FRead, FSeek, FError, MemoRead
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
