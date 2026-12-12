/*
 * $DOC$
 * $NAME$
 * L2Bin
 *
 * $ONELINER$
 * Convert a number to four bytes of a 32-bit number
 *
 * $SYNTAX$
 * const char *L2Bin( int number );
 *
 * $ARGUMENTS$
 * `number` - The number to store.
 *
 * $RETURNS$
 * Four bytes, the low byte first, followed by a zero byte. The result remains valid until the next `L2Bin()` call.
 *
 * $DESCRIPTION$
 * Make the bytes of a 32-bit number for a binary file or a record. The bytes are data, not text: any of them may be zero, so their length is always 4 and `strlen()` must not be used on them. `Bin2L()` reads them back.
 *
 * $SEEALSO$
 * Bin2L, I2Bin, FWrite
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *bytes = L2Bin( 100000 );

   for( int i = 0; i < 4; ++i )
      printf( "%02X ", ( unsigned char )bytes[ i ] );

   printf( "\nRead back: %d\n", Bin2L( bytes ) );
   return 0;
}
