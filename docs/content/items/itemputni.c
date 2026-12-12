/*
 * $DOC$
 * $NAME$
 * ItemPutNI
 *
 * $ONELINER$
 * Store an integer in an ITEM
 *
 * $SYNTAX$
 * ITEM *ItemPutNI( ITEM *item, int value );
 *
 * $ARGUMENTS$
 * `item`  - is an existing ITEM to replace. Pass `NULL` to allocate a new ITEM.
 * `value` - is the signed int to store.
 *
 * $RETURNS$
 * The destination ITEM, or a new caller-owned ITEM when item is NULL.
 *
 * $DESCRIPTION$
 * Sets the type to IT_INTEGER. Read it with ItemGetNI(). Release a newly allocated ITEM with ItemRelease().
 *
 * $OUTPUT$
 * 42
 *
 * $SEEALSO$
 * ItemGetNI, ItemType, ItemRelease
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *item = ItemPutNI( NULL, 42 );

   printf( "%d\n", ItemGetNI( item ) );
   ItemRelease( item );

   return 0;
}
