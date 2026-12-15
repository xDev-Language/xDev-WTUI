/*
 * $DOC$
 * $NAME$
 * Day
 *
 * $ONELINER$
 * Return the day of the month as a numeric value
 *
 * $SYNTAX$
 * int Day( int date );
 *
 * $ARGUMENTS$
 * `date` - Date encoded as the integer YYYYMMDD, for example 20261201.
 *
 * $RETURNS$
 * The day field, or 0 for a nonpositive date.
 *
 * $DESCRIPTION$
 * Read the `DD` field of a `YYYYMMDD` date. The result is useful when displaying the day next to `CMonth()` and `Year()` or when grouping valid dates by day of the month. A nonpositive date gives `0`.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%d\n", Day( 19901010 ) );

   return 0;
}
