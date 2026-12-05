/*
 * $DOC$
 * $NAME$
 * ArrayIns
 *
 * $ONELINER$
 * Insert a NIL element into an array
 *
 * $SYNTAX$
 * int ArrayIns( ITEM *array, size_t index );
 *
 * $ARGUMENTS$
 * `array` - Array to access.
 * `index` - Element position, counted from 1.
 *
 * $RETURNS$
 * 1; 0 when index is 0 or greater than the length of the array.
 *
 * $DESCRIPTION$
 * As AIns(): the elements from index move one place right and the element at index becomes NIL. The last element is released, the length does not change; ArraySize() first keeps the last element.
 *
 * $SEEALSO$
 * AIns, ASize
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

   ArraySetC( array, 1, "First" );
   ArraySetC( array, 2, "Second" );

   ArrayIns( array, 1 );
   puts( ArrayGetCPtr( array, 2 ) );
   ItemRelease( array );

   return 0;
}
