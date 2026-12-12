/*
 * $DOC$
 * $NAME$
 * ItemGetCPtr
 *
 * $ONELINER$
 * Read the text stored in an ITEM
 *
 * $SYNTAX$
 * const char *ItemGetCPtr( const ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - is the ITEM to read.
 *
 * $RETURNS$
 * A pointer to the stored string, or an empty string for NULL or a value of another type.
 *
 * $DESCRIPTION$
 * The ITEM owns the string. Copy the text if it must remain available after the ITEM is changed or released.
 *
 * $OUTPUT$
 * Ready
 *
 * $SEEALSO$
 * ItemGetCLen, ItemPutC, ItemPutCL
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
