/*
 * $DOC$
 * $NAME$
 * Seconds
 *
 * $ONELINER$
 * Return the number of seconds elapsed since midnight
 *
 * $SYNTAX$
 * double Seconds( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * Local time since midnight in seconds, with hundredths of a second.
 *
 * $DESCRIPTION$
 * Read the local time of day as seconds since midnight, with hundredths of a second. Subtract two readings for a short elapsed-time measurement on the same day. The number rolls over at midnight and can change when the system clock is adjusted. Use `OsTime()` for a display string.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Seconds since midnight: %.2f\n", Seconds() );

   return 0;
}
