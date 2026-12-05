/*
 * $DOC$
 * $NAME$
 * ItemPutND
 *
 * $ONELINER$
 * Store a double in an ITEM
 *
 * $SYNTAX$
 * ITEM *ItemPutND( ITEM *item, double value );
 *
 * $ARGUMENTS$
 * `item`  - is an existing ITEM to replace. Pass `NULL` to allocate a new ITEM.
 * `value` - is the double to store.
 *
 * $RETURNS$
 * The destination ITEM, or a new caller-owned ITEM when item is NULL.
 *
 * $DESCRIPTION$
 * Sets the type to IT_DOUBLE. Read it with ItemGetND(). Release a newly allocated ITEM with ItemRelease().
 *
 * $OUTPUT$
 * 12.5
 *
 * $SEEALSO$
 * ItemGetND, ItemType, ItemRelease
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *item = ItemPutND( NULL, 12.5 );

   printf( "%.1f\n", ItemGetND( item ) );
   ItemRelease( item );

   return 0;
}
