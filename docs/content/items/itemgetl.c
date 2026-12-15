/*
 * $DOC$
 * $NAME$
 * ItemGetL
 *
 * $ONELINER$
 * Read a logical value from an ITEM
 *
 * $SYNTAX$
 * int ItemGetL( const ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - is the ITEM to read.
 *
 * $RETURNS$
 * 1 for a true logical ITEM, otherwise 0.
 *
 * $DESCRIPTION$
 * Use ItemType() when the caller must distinguish a false value from a value of another type.
 *
 * $OUTPUT$
 * true
 *
 * $SEEALSO$
 * ItemPutL, ItemType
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
