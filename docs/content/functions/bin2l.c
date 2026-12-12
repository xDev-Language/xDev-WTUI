/*
 * $DOC$
 * $NAME$
 * Bin2L
 *
 * $ONELINER$
 * Convert four bytes to a 32-bit signed number
 *
 * $SYNTAX$
 * int Bin2L( const char *bytes );
 *
 * $ARGUMENTS$
 * `bytes` - At least four bytes, the low byte first.
 *
 * $RETURNS$
 * The number from -2147483648 to 2147483647. 0 for `NULL`.
 *
 * $DESCRIPTION$
 * Read a 32-bit number from a binary file or a record, in the little endian order. Always four bytes are read, so the buffer must hold at least four. `L2Bin()` does the opposite.
 *
 * $SEEALSO$
 * L2Bin, Bin2I, Bin2W, FRead
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   /* 0x000186A0 is 100000 */
   const char bytes[ 4 ] = { ( char )0xA0, ( char )0x86, 0x01, 0x00 };

   printf( "Record count: %d\n", Bin2L( bytes ) );
   return 0;
}
