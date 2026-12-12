/*
 * $DOC$
 * $NAME$
 * ItemGetCLen
 *
 * $ONELINER$
 * Get the number of bytes in an ITEM string
 *
 * $SYNTAX$
 * size_t ItemGetCLen( const ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - is the ITEM to read.
 *
 * $RETURNS$
 * The stored string length in bytes, or 0 for NULL or a value of another type.
 *
 * $DESCRIPTION$
 * The count excludes the terminating NUL. A UTF-8 character may use several bytes.
 *
 * $OUTPUT$
 * 5 bytes
 *
 * $SEEALSO$
 * ItemGetCPtr, ItemPutCL, ItemPutStrUTF8
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *item = ItemPutStrUTF8( NULL, "Caf\xC3\xA9" );

   printf( "%zu bytes\n", ItemGetCLen( item ) );
   ItemRelease( item );

   return 0;
}
