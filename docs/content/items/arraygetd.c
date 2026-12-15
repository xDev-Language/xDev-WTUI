/*
 * $DOC$
 * $NAME$
 * ArrayGetD
 *
 * $ONELINER$
 * Return the date of an array element
 *
 * $SYNTAX$
 * int ArrayGetD( const ITEM *array, size_t index );
 *
 * $ARGUMENTS$
 * `array` - Array to access.
 * `index` - Element position, counted from 1.
 *
 * $RETURNS$
 * The stored YYYYMMDD date, or 0 for a missing element or a different type.
 *
 * $DESCRIPTION$
 * Reads an IT_DATE value. Use ArraySetD() to store a date and DToC() to format it for display.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *array = Array( 2 );

   if( !array )
      return 1;

   ArraySetD( array, 1, 19901010 );
   printf( "%s\n", DToS( ArrayGetD( array, 1 ) ) );
   ItemRelease( array );

   return 0;
}
