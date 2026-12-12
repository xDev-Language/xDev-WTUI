/*
 * $DOC$
 * $NAME$
 * Empty
 *
 * $ONELINER$
 * Determine if a value is empty
 *
 * $SYNTAX$
 * xBool Empty( const ITEM *value );
 *
 * $ARGUMENTS$
 * `value` - The item to test. `NULL` counts as empty.
 *
 * $RETURNS$
 * T when the value is empty, F otherwise.
 *
 * $DESCRIPTION$
 * What is empty depends on the type of the item: NIL, a string that holds nothing but spaces, tabs and line ends, the number 0, the empty date, the logical value F, an array without elements and the pointer `NULL`. A code block is never empty.
 *
 * $SEEALSO$
 * ItemNew, ItemPutC, ItemPutNI, ItemRelease
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *value = ItemNew( NULL );

   printf( "NIL:      %s\n", Empty( value ) ? "empty" : "not empty" );

   ItemPutC( value, "   " );
   printf( "\"   \":    %s\n", Empty( value ) ? "empty" : "not empty" );

   ItemPutNI( value, 5 );
   printf( "5:        %s\n", Empty( value ) ? "empty" : "not empty" );

   ItemRelease( value );
   return 0;
}
