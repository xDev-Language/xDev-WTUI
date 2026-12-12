/*
 * $DOC$
 * $NAME$
 * I2Bin
 *
 * $ONELINER$
 * Convert a number to two bytes of a 16-bit number
 *
 * $SYNTAX$
 * const char *I2Bin( int number );
 *
 * $ARGUMENTS$
 * `number` - The number to store. Only its low 16 bits are kept.
 *
 * $RETURNS$
 * Two bytes, the low byte first, followed by a zero byte. The result remains valid until the next `I2Bin()` call.
 *
 * $DESCRIPTION$
 * Make the bytes of a 16-bit number for a binary file or a record. The bytes are data, not text: either of them may be zero, so their length is always 2 and `strlen()` must not be used on them. Write them with a function that takes a length. `Bin2I()` and `Bin2W()` read them back.
 *
 * $SEEALSO$
 * Bin2I, Bin2W, L2Bin, FWrite
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *bytes = I2Bin( 258 );

   printf( "258 is stored as %02X %02X\n", ( unsigned char )bytes[ 0 ], ( unsigned char )bytes[ 1 ] );
   printf( "Read back: %d\n", Bin2I( bytes ) );
   return 0;
}
