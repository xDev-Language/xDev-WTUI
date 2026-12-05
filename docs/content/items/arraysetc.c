/*
 * $DOC$
 * $NAME$
 * ArraySetC
 *
 * $ONELINER$
 * Put a copy of a text into an array element
 *
 * $SYNTAX$
 * int ArraySetC( ITEM *array, size_t index, const char *value );
 *
 * $ARGUMENTS$
 * `array` - Array to access.
 * `index` - Element position, counted from 1.
 * `value` - NUL-terminated text to copy, or NULL to store an empty string.
 *
 * $RETURNS$
 * 1; 0 outside the array. The index counts from 1.
 *
 * $DESCRIPTION$
 * The element gets its own copy of value; NULL gives "".
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *array = Array( 2 );

   if( !array )
      return 1;

   ArraySetC( array, 1, "Open" );
   printf( "%s\n", ArrayGetCPtr( array, 1 ) );
   ItemRelease( array );

   return 0;
}
