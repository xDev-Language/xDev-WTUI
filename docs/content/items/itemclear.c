/*
 * $DOC$
 * $NAME$
 * ItemClear
 *
 * $ONELINER$
 * Reset an ITEM to NIL
 *
 * $SYNTAX$
 * void ItemClear( ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - is the value to clear. Passing `NULL` leaves everything unchanged.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Releases the string or array storage owned by the value. The ITEM itself remains available for reuse.
 *
 * $OUTPUT$
 * NIL
 * 42
 *
 * $SEEALSO$
 * ItemNew, ItemRelease, ItemType
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *item = ItemPutC( NULL, "Ready" );

   ItemClear( item );
   puts( ItemType( item ) == IT_NIL ? "NIL" : "Value" );
   ItemPutNI( item, 42 );
   printf( "%d\n", ItemGetNI( item ) );
   ItemRelease( item );

   return 0;
}
