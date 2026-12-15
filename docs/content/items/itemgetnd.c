/*
 * $DOC$
 * $NAME$
 * ItemGetND
 *
 * $ONELINER$
 * Read a double from an ITEM
 *
 * $SYNTAX$
 * double ItemGetND( const ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - is the ITEM to read.
 *
 * $RETURNS$
 * The stored double, an integer converted to double, or 0.0 for other types.
 *
 * $DESCRIPTION$
 * Converting a large integer to double can lose precision. Use ItemGetNInt() to keep an integer in its original form.
 *
 * $OUTPUT$
 * 12.5
 *
 * $SEEALSO$
 * ItemPutND, ItemType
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
