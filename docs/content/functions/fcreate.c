/*
 * $DOC$
 * $NAME$
 * FCreate
 *
 * $ONELINER$
 * Create a file or empty an existing one
 *
 * $SYNTAX$
 * int FCreate( const char *fileName, int attributes );
 *
 * $ARGUMENTS$
 * `fileName`   - Path to the file, UTF-8. A name without a directory is in the current directory.
 * `attributes` - Attributes from xdev-fileio.h, added together. `NIL` uses `FC_NORMAL`.
 *
 * $RETURNS$
 * A file handle, or `F_ERROR` (-1) if the file could not be created.
 *
 * $DESCRIPTION$
 * Make a new file, or cut an existing one down to no bytes, and open it for reading and writing. The attributes are `FC_NORMAL`, `FC_READONLY`, `FC_HIDDEN` and `FC_SYSTEM`. Hidden and system work only on Windows. Close the handle with `FClose()` and use `FError()` to inspect a failure.
 *
 * $SEEALSO$
 * FOpen, FWrite, FClose, FError, FErase
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-fileio.h"

int main( void )
{
   int handle = FCreate( "notes.txt", FC_NORMAL );

   if( handle == F_ERROR )
      return 1;

   FWrite( handle, "First line\n", NIL );
   FClose( handle );

   return 0;
}
