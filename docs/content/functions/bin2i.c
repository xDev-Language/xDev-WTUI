/*
 * $DOC$
 * $NAME$
 * Bin2I
 *
 * $ONELINER$
 * Convert two bytes to a 16-bit signed number
 *
 * $SYNTAX$
 * int Bin2I( const char *bytes );
 *
 * $ARGUMENTS$
 * `bytes` - At least two bytes, the low byte first.
 *
 * $RETURNS$
 * The number from -32768 to 32767. 0 for `NULL`.
 *
 * $DESCRIPTION$
 * Read a 16-bit number from a binary file or a record, in the little endian order that DOS programs wrote. Always two bytes are read, also when one of them is zero, so the buffer must hold at least two. `I2Bin()` does the opposite.
 *
 * $SEEALSO$
 * I2Bin, Bin2W, Bin2L, FRead
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char bytes[ 2 ] = { ( char )0xFE, ( char )0xFF };

   printf( "FE FF as a signed number: %d\n", Bin2I( bytes ) );
   return 0;
}
