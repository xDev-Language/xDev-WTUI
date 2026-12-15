/*
 * $DOC$
 * $NAME$
 * ArrayGetNI
 *
 * $ONELINER$
 * Read an array element as an int
 *
 * $SYNTAX$
 * int ArrayGetNI( const ITEM *array, size_t index );
 *
 * $ARGUMENTS$
 * `array` - is the array to access.
 * `index` - is the one-based element position.
 *
 * $RETURNS$
 * The numeric value converted to int, or 0 for an invalid index or an element of another type.
 *
 * $DESCRIPTION$
 * Uses the same conversion as ItemGetNI(). Use ArrayGetNInt() for a signed 64-bit integer.
 *
 * $OUTPUT$
 * 42
 *
 * $SEEALSO$
 * ArraySetNI, ArrayGetNInt, ItemGetNI
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *array = Array( 2 );

   ArraySetNI( array, 1, 42 );
   printf( "%d\n", ArrayGetNI( array, 1 ) );
   ItemRelease( array );

   return 0;
}
