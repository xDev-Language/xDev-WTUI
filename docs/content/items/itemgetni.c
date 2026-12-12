/*
 * $DOC$
 * $NAME$
 * ItemGetNI
 *
 * $ONELINER$
 * Read an integer from an ITEM
 *
 * $SYNTAX$
 * int ItemGetNI( const ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - is the ITEM to read.
 *
 * $RETURNS$
 * The numeric value as an int, or 0 for other types. Representable fractional values are truncated toward zero and the integer result is clamped to the range of int.
 *
 * $DESCRIPTION$
 * Use ItemGetNInt() if you need integers outside the range of int.
 *
 * $OUTPUT$
 * 42
 *
 * $SEEALSO$
 * ItemPutNI, ItemType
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
