/*
 * $DOC$
 * $NAME$
 * ItemArrayNew
 *
 * $ONELINER$
 * Allocate a new one-dimensional ITEM array
 *
 * $SYNTAX$
 * ITEM *ItemArrayNew( size_t length );
 *
 * $ARGUMENTS$
 * `length` - is the number of slots to allocate.
 *
 * $RETURNS$
 * A new caller-owned array containing NIL slots.
 *
 * $DESCRIPTION$
 * Use ItemRelease() to free the array and the values it owns. Element positions begin at 1.
 *
 * $OUTPUT$
 * Open
 *
 * $SEEALSO$
 * Array, ArrayNew, ArrayLen, ItemRelease
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *array = ItemArrayNew( 2 );

   ArraySetC( array, 1, "Open" );
   puts( ArrayGetCPtr( array, 1 ) );
   ItemRelease( array );

   return 0;
}
