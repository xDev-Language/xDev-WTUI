/*
 * $DOC$
 * $NAME$
 * GtSetCursorBlinkRate
 *
 * $ONELINER$
 * Set the cursor blink interval
 *
 * $SYNTAX$
 * void GtSetCursorBlinkRate( int rate );
 *
 * $ARGUMENTS$
 * `rate` - is the blink interval in milliseconds. Use 0 for a steady cursor.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Requests a cursor blink rate from the active driver. Query the effective setting with GtGetCursorBlinkRate().
 *
 * $SEEALSO$
 * GtGetCursorBlinkRate, SetCursor
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   int previous = GtGetCursorBlinkRate();

   GtSetCursorBlinkRate( 250 );
   printf( "Cursor blink interval (ms): %d\n", GtGetCursorBlinkRate() );
   GtSetCursorBlinkRate( previous );

   return 0;
}
