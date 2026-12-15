/*
 * $DOC$
 * $NAME$
 * ItemPutCLPtr
 *
 * $ONELINER$
 * Transfer ownership of a text buffer to an ITEM
 *
 * $SYNTAX$
 * ITEM *ItemPutCLPtr( ITEM *item, char *value, size_t length );
 *
 * $ARGUMENTS$
 * `item`   - is an existing ITEM to replace. Pass `NULL` to allocate a new ITEM.
 * `value`  - points to a heap buffer whose byte at offset `length` is NUL.
 * `length` - counts the text bytes before the terminator.
 *
 * $RETURNS$
 * The destination ITEM, or a new caller-owned ITEM when item is NULL.
 *
 * $DESCRIPTION$
 * Stores the supplied buffer directly. Allocate it with a compatible allocator such as malloc(). ItemClear() or ItemRelease() will free it when the ITEM no longer owns it.
 *
 * $OUTPUT$
 * Ready
 *
 * $SEEALSO$
 * ItemPutCL, ItemGetCPtr, ItemRelease
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main( void )
{
   char *text = malloc( sizeof( "Ready" ) );

   if( !text )
      return 1;

   memcpy( text, "Ready", sizeof( "Ready" ) );
   ITEM *item = ItemPutCLPtr( NULL, text, sizeof( "Ready" ) - 1 );
   puts( ItemGetCPtr( item ) );
   ItemRelease( item );

   return 0;
}
