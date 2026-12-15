/*
 * $DOC$
 * $NAME$
 * ItemGetPtr
 *
 * $ONELINER$
 * Read a data pointer from an ITEM
 *
 * $SYNTAX$
 * void *ItemGetPtr( const ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - is the ITEM to read.
 *
 * $RETURNS$
 * The stored pointer, or NULL for a NULL input or a value of another type.
 *
 * $DESCRIPTION$
 * The pointer retains its original ownership. Use it only while the referenced object is valid.
 *
 * $OUTPUT$
 * 42
 *
 * $SEEALSO$
 * ItemPutPtr, ItemType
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
