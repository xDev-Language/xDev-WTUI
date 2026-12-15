/*
 * $DOC$
 * $NAME$
 * ItemGetD
 *
 * $ONELINER$
 * Return the date of a value
 *
 * $SYNTAX$
 * int ItemGetD( const ITEM *item );
 *
 * $ARGUMENTS$
 * `item` - Value to read.
 *
 * $RETURNS$
 * The stored YYYYMMDD integer, or 0 for NULL or a value of another type.
 *
 * $DESCRIPTION$
 * Reads an IT_DATE value produced by ItemPutD() without formatting or parsing it.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *item = ItemNew( NULL );

   if( !item )
      return 1;

   ItemPutD( item, 19901010 );
   printf( "%s\n", DToS( ItemGetD( item ) ) );
   ItemRelease( item );

   return 0;
}
