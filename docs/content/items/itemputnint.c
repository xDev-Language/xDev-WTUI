/*
 * $DOC$
 * $NAME$
 * ItemPutNInt
 *
 * $ONELINER$
 * Store a signed 64-bit integer in an ITEM
 *
 * $SYNTAX$
 * ITEM *ItemPutNInt( ITEM *item, int64_t value );
 *
 * $ARGUMENTS$
 * `item`  - is an existing ITEM to replace. Pass `NULL` to allocate a new ITEM.
 * `value` - is the signed 64-bit integer to store.
 *
 * $RETURNS$
 * The destination ITEM, or a new caller-owned ITEM when item is NULL.
 *
 * $DESCRIPTION$
 * Sets the type to IT_INTEGER. Read it with ItemGetNInt(). Release a newly allocated ITEM with ItemRelease().
 *
 * $OUTPUT$
 * 5000000000
 *
 * $SEEALSO$
 * ItemGetNInt, ItemType, ItemRelease
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <inttypes.h>
#include <stdio.h>

int main( void )
{
   ITEM *item = ItemPutNInt( NULL, INT64_C( 5000000000 ) );

   printf( "%" PRId64 "\n", ItemGetNInt( item ) );
   ItemRelease( item );

   return 0;
}
