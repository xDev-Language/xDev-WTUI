/*
 * $DOC$
 * $NAME$
 * ItemGetBlock
 *
 * $ONELINER$
 * Read an ItemBlock callback from an ITEM
 *
 * $SYNTAX$
 * ItemBlock ItemGetBlock( const ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - is the ITEM to read.
 *
 * $RETURNS$
 * The stored callback, or NULL if the input is NULL or has another type.
 *
 * $DESCRIPTION$
 * Check the returned function pointer before calling it.
 *
 * $OUTPUT$
 * 42
 *
 * $SEEALSO$
 * ItemPutBlock, ItemType
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

static int doubleValue( int value )
{
   return value * 2;
}

int main( void )
{
   ITEM     *item      = ItemPutBlock( NULL, doubleValue );
   ItemBlock operation = ItemGetBlock( item );

   if( operation )
      printf( "%d\n", operation( 21 ) );
   ItemRelease( item );

   return 0;
}
