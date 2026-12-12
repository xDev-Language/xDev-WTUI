/*
 * $DOC$
 * $NAME$
 * ItemPutPtr
 *
 * $ONELINER$
 * Store a data pointer in an ITEM
 *
 * $SYNTAX$
 * ITEM *ItemPutPtr( ITEM *item, void *value );
 *
 * $ARGUMENTS$
 * `item`  - is an existing ITEM to replace. Pass `NULL` to allocate a new ITEM.
 * `value` - is the pointer to store.
 *
 * $RETURNS$
 * The destination ITEM, or a new caller-owned ITEM when item is NULL.
 *
 * $DESCRIPTION$
 * Stores the address as IT_POINTER. The caller manages the lifetime of the object at that address.
 *
 * $OUTPUT$
 * 42
 *
 * $SEEALSO$
 * ItemGetPtr, ItemType
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   int   count  = 42;
   ITEM *item   = ItemPutPtr( NULL, &count );
   int  *stored = ItemGetPtr( item );

   if( stored )
      printf( "%d\n", *stored );
   ItemRelease( item );

   return 0;
}
