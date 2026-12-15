/*
 * $DOC$
 * $NAME$
 * ArrayGetL
 *
 * $ONELINER$
 * Return the logical value of an array element
 *
 * $SYNTAX$
 * int ArrayGetL( const ITEM *array, size_t index );
 *
 * $ARGUMENTS$
 * `array` - Array to access.
 * `index` - Element position, counted from 1.
 *
 * $RETURNS$
 * 1 if the stored logical value is true, otherwise 0.
 *
 * $DESCRIPTION$
 * Reads a logical value. A false value, a missing element and an element with a different type all return 0.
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

   ArraySetL( array, 1, T );
   printf( "%s\n", ArrayGetL( array, 1 ) ? "yes" : "no" );
   ItemRelease( array );

   return 0;
}
