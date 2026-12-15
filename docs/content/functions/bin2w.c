/*
 * $DOC$
 * $NAME$
 * Bin2W
 *
 * $ONELINER$
 * Convert two bytes to a 16-bit unsigned number
 *
 * $SYNTAX$
 * int Bin2W( const char *bytes );
 *
 * $ARGUMENTS$
 * `bytes` - At least two bytes, the low byte first.
 *
 * $RETURNS$
 * The number from 0 to 65535. 0 for `NULL`.
 *
 * $DESCRIPTION$
 * The same two bytes as for `Bin2I()`, read without a sign: lengths and counts in the headers of files are stored this way. The bytes that `I2Bin()` makes can be read back with either function.
 *
 * $SEEALSO$
 * Bin2I, Bin2L, I2Bin
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char bytes[ 2 ] = { ( char )0xFE, ( char )0xFF };

   printf( "FE FF as an unsigned number: %d\n", Bin2W( bytes ) );
   return 0;
}
