/*
 * $DOC$
 * $NAME$
 * FWrite
 *
 * $ONELINER$
 * Write to an open file
 *
 * $SYNTAX$
 * int FWrite( int handle, const char *buffer, int bytes );
 *
 * $ARGUMENTS$
 * `handle` - Handle from `FOpen()` or `FCreate()`.
 * `buffer` - The bytes to write.
 * `bytes`  - Number of bytes to write. `NIL` writes the buffer as text, up to its zero byte.
 *
 * $RETURNS$
 * The number of bytes written. Less than `bytes` on an error, a full disk among them.
 *
 * $DESCRIPTION$
 * Write at the current position of the file, which then moves past the written bytes. Nothing is added to the data: write the line ends yourself. Give the length for binary data such as the result of `I2Bin()`, because it may hold zero bytes.
 *
 * Compare the result with the number of bytes asked for and use `FError()` to inspect a failure.
 *
 * $SEEALSO$
 * FCreate, FOpen, FRead, FSeek, FClose, FError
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

   /* A text, then the two bytes of a 16-bit number */
   FWrite( handle, "Count:", NIL );
   if( FWrite( handle, I2Bin( 258 ), 2 ) != 2 )
   {
      FClose( handle );
      return 1;
   }

   return FClose( handle ) ? 0 : 1;
}
