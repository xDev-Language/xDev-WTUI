/*
 * $DOC$
 * $NAME$
 * FReadStr
 *
 * $ONELINER$
 * Read a string from an open file
 *
 * $SYNTAX$
 * const char *FReadStr( int handle, int bytes );
 *
 * $ARGUMENTS$
 * `handle` - Handle from `FOpen()` or `FCreate()`.
 * `bytes`  - The most bytes to read.
 *
 * $RETURNS$
 * The text read. An empty string at the end of the file or on an error. The result remains valid until the next `FReadStr()` call.
 *
 * $DESCRIPTION$
 * Read up to `bytes` bytes from the current position as text. When a zero byte is among them, the text ends there and the position of the file goes just past that zero, so the next call reads the next text. Use `FRead()` for binary data and `FError()` to tell an error from the end of the file.
 *
 * $SEEALSO$
 * FRead, FOpen, FSeek, FError
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-fileio.h"

#include <stdio.h>

int main( void )
{
   int handle = FOpen( "README.md", FO_READ );

   if( handle == F_ERROR )
      return 1;

   printf( "The file begins with: %s\n", FReadStr( handle, 40 ) );

   return FClose( handle ) ? 0 : 1;
}
