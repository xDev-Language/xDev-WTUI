/*
 * $DOC$
 * $NAME$
 * GtGetCursorBlinkRate
 *
 * $ONELINER$
 * Get the cursor blink interval
 *
 * $SYNTAX$
 * int GtGetCursorBlinkRate( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The driver’s cursor blink interval in milliseconds.
 *
 * $DESCRIPTION$
 * A zero interval disables blinking on drivers that implement this setting. On WVT the interval is the duration of each visible or hidden phase.
 *
 * $SEEALSO$
 * GtSetCursorBlinkRate
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Cursor blink interval (ms): %d\n", GtGetCursorBlinkRate() );

   return 0;
}
