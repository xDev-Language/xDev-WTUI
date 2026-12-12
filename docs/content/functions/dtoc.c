/*
 * $DOC$
 * $NAME$
 * DToC
 *
 * $ONELINER$
 * Convert a date value to a character string
 *
 * $SYNTAX$
 * const char *DToC( int date );
 *
 * $ARGUMENTS$
 * `date` - Date encoded as the integer YYYYMMDD, for example 20261201.
 *
 * $RETURNS$
 * A pointer to the formatted text in a shared buffer.
 *
 * $DESCRIPTION$
 * Format a `YYYYMMDD` date for display using the current `_SET_DATEFORMAT` string. For an empty date, the day, month and year fields are rendered as spaces while the separators remain. Only the first 10 characters of the format are used. Copy the text if it must remain available after the next `DToC()` call.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-set.h"

#include <stdio.h>

int main( void )
{
   SetC( _SET_DATEFORMAT, "mm/dd/yyyy" );
   puts( DToC( 19901010 ) );

   return 0;
}
