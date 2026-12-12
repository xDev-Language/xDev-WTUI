/*
 * $DOC$
 * $NAME$
 * ItemPutL
 *
 * $ONELINER$
 * Store a logical value in an ITEM
 *
 * $SYNTAX$
 * ITEM *ItemPutL( ITEM *item, int value );
 *
 * $ARGUMENTS$
 * `item`  - is an existing ITEM to replace. Pass `NULL` to allocate a new ITEM.
 * `value` - stores 0 as false and any nonzero value as true.
 *
 * $RETURNS$
 * The destination ITEM, or a new caller-owned ITEM when item is NULL.
 *
 * $DESCRIPTION$
 * Sets the type to IT_LOGICAL. Read it with ItemGetL(). Release a newly allocated ITEM with ItemRelease().
 *
 * $OUTPUT$
 * true
 *
 * $SEEALSO$
 * ItemGetL, ItemType, ItemRelease
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *item = ItemPutL( NULL, T );

   puts( ItemGetL( item ) ? "true" : "false" );
   ItemRelease( item );

   return 0;
}
