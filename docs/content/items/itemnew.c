/*
 * $DOC$
 * $NAME$
 * ItemNew
 *
 * $ONELINER$
 * Allocate a new ITEM
 *
 * $SYNTAX$
 * ITEM *ItemNew( const ITEM *source );
 *
 * $ARGUMENTS$
 * `source` - is an existing value to copy. Pass `NULL` to create a NIL value.
 *
 * $RETURNS$
 * A new ITEM owned by the caller.
 *
 * $DESCRIPTION$
 * A string is copied into independent storage; an array is not copied: the new ITEM holds the same array. AClone() duplicates an array. Release the new ITEM with ItemRelease().
 *
 * $OUTPUT$
 * Open
 *
 * $SEEALSO$
 * ItemCopy, ItemRelease, ItemType
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *original = ItemPutC( NULL, "Open" );
   ITEM *copy     = ItemNew( original );

   ItemRelease( original );
   puts( ItemGetCPtr( copy ) );
   ItemRelease( copy );

   return 0;
}
