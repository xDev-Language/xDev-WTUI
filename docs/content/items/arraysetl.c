/*
 * $DOC$
 * $NAME$
 * ArraySetL
 *
 * $ONELINER$
 * Put a logical value into an array element
 *
 * $SYNTAX$
 * int ArraySetL( ITEM *array, size_t index, int value );
 *
 * $ARGUMENTS$
 * `array` - Array to access.
 * `index` - Element position, counted from 1.
 * `value` - Zero for false or nonzero for true.
 *
 * $RETURNS$
 * 1; 0 outside the array. The index counts from 1.
 *
 * $DESCRIPTION$
 * Replaces the slot with a logical value of type IT_LOGICAL. Use ArrayGetL() to read it.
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
