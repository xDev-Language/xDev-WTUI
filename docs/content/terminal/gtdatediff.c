/*
 * $DOC$
 * $NAME$
 * GtDateDiff
 *
 * $ONELINER$
 * Find the number of days between two dates
 *
 * $SYNTAX$
 * int GtDateDiff( int date1, int date2 );
 *
 * $ARGUMENTS$
 * `date1` - is a date encoded as YYYYMMDD.
 * `date2` - is a date encoded as YYYYMMDD.
 *
 * $RETURNS$
 * The signed difference date1 minus date2 in days, or 0 if either date is nonpositive.
 *
 * $DESCRIPTION$
 * The result is positive when the first date comes later. The calculation uses calendar dates without a time of day.
 *
 * $OUTPUT$
 * Days: 2
 *
 * $SEEALSO$
 * GtDateAdd
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Days: %d\n", GtDateDiff( 20240301, 20240228 ) );

   return 0;
}
