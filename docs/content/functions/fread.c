/*
 * $DOC$
 * $NAME$
 * FRead
 *
 * $ONELINER$
 * Read bytes from an open file into a buffer
 *
 * $SYNTAX$
 * int FRead( int handle, char *buffer, int bytes );
 *
 * $ARGUMENTS$
 * `handle` - File handle open for reading.
 * `buffer` - Writable buffer with room for at least `bytes` bytes.
 * `bytes`  - Maximum number of bytes to read. A value of 0 or less reads nothing.
 *
 * $RETURNS$
 * The number of bytes read. A result of 0 can mean end of file or an error. Check `FError()` to distinguish them.
 *
 * $DESCRIPTION$
 * Reading begins at the current file position. The result can be shorter than the request near the end of the file. `FRead()` writes only the bytes read and leaves adding a string terminator to the caller.
 *
 * $SEEALSO$
 * FOpen, FSeek, FError, FClose
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-fileio.h"

#include <stdio.h>

int main( void )
{
   char buffer[ 64 ];
   int  handle = FOpen( "README.md", FO_READ );

   if( handle == F_ERROR )
      return 1;

   int   count  = FRead( handle, buffer, sizeof( buffer ) );
   int   error  = FError();
   xBool closed = FClose( handle );

   if( error )
      return 1;

   fwrite( buffer, 1, ( size_t )count, stdout );
   return closed ? 0 : 1;
}
