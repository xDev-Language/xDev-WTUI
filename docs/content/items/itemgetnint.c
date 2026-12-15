/*
 * $DOC$
 * $NAME$
 * ItemGetNInt
 *
 * $ONELINER$
 * Read a signed 64-bit integer from an ITEM
 *
 * $SYNTAX$
 * int64_t ItemGetNInt( const ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - is the ITEM to read.
 *
 * $RETURNS$
 * The stored signed 64-bit integer. Finite doubles that fit after truncation are truncated toward zero. Other types and non-finite doubles return 0.
 *
 * $DESCRIPTION$
 * Use ItemGetND() to retain the fractional part of a double.
 *
 * $OUTPUT$
 * 5000000000
 *
 * $SEEALSO$
 * ItemPutNInt, ItemType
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
