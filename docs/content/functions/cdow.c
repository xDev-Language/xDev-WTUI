/*
 * $DOC$
 * $NAME$
 * CDoW
 *
 * $ONELINER$
 * Convert a date value to a character day of the week
 *
 * $SYNTAX$
 * const char *CDoW( int date );
 *
 * $ARGUMENTS$
 * `date` - Date encoded as the integer YYYYMMDD, for example 20261201.
 *
 * $RETURNS$
 * The English weekday name, or an empty string for a nonpositive date.
 *
 * $DESCRIPTION$
 * Use the English weekday name as a label in a screen or report. `CDoW()` uses `DoW()` to find the weekday and returns a read-only string. An empty date gives an empty string.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( CDoW( 19901010 ) );

   return 0;
}
