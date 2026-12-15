/*
 * $DOC$
 * $NAME$
 * ItemPutC
 *
 * $ONELINER$
 * Copy a string into an ITEM
 *
 * $SYNTAX$
 * ITEM *ItemPutC( ITEM *item, const char *value );
 *
 * $ARGUMENTS$
 * `item`  - is an existing ITEM to replace. Pass `NULL` to allocate a new ITEM.
 * `value` - is a NUL-terminated string. Pass `NULL` to store an empty string.
 *
 * $RETURNS$
 * The destination ITEM, or a new caller-owned ITEM when item is NULL.
 *
 * $DESCRIPTION$
 * Stores an independent copy of the input. Use ItemPutCL() if you already know the number of bytes.
 *
 * $OUTPUT$
 * Ready
 *
 * $SEEALSO$
 * ItemGetCPtr, ItemPutCL, ItemRelease
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *item = ItemPutC( NULL, "Ready" );

   puts( ItemGetCPtr( item ) );
   ItemRelease( item );

   return 0;
}
