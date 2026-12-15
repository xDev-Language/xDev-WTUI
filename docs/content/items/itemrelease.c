/*
 * $DOC$
 * $NAME$
 * ItemRelease
 *
 * $ONELINER$
 * Free a caller-owned ITEM
 *
 * $SYNTAX$
 * void ItemRelease( ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - is an allocated ITEM owned by the caller, or `NULL`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Releases the ITEM and the storage it owns, including strings and array elements. A pointer returned by ArrayGetItemPtr() belongs to its array and is released through the owning array.
 *
 * $OUTPUT$
 * 42
 *
 * $SEEALSO$
 * ItemNew, ItemClear, ArrayGetItemPtr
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
