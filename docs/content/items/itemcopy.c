/*
 * $DOC$
 * $NAME$
 * ItemCopy
 *
 * $ONELINER$
 * Copy one ITEM into another
 *
 * $SYNTAX$
 * void ItemCopy( ITEM *destination, const ITEM *source );
 *
 * $ARGUMENTS$
 * `destination` - is the ITEM to replace.
 * `source`      - is the value to copy. Pass `NULL` to clear the destination.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * The destination owns an independent copy of a string. An array is not copied: the destination holds the same array, and a change of its elements is seen through both. AClone() duplicates an array. Pointer and callback values retain the addresses stored in the source.
 *
 * $OUTPUT$
 * Open
 *
 * $SEEALSO$
 * ItemNew, ItemClear, ArraySet
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *source      = ItemPutC( NULL, "Open" );
   ITEM *destination = ItemNew( NULL );

   ItemCopy( destination, source );
   ItemRelease( source );
   puts( ItemGetCPtr( destination ) );
   ItemRelease( destination );

   return 0;
}
