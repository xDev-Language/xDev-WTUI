/*
 * $DOC$
 * $NAME$
 * GtSetCloseMode
 *
 * $ONELINER$
 * Set the window close mode
 *
 * $SYNTAX$
 * void GtSetCloseMode( int mode );
 *
 * $ARGUMENTS$
 * `mode` - selects `CLOSE_QUIT`, `CLOSE_KEY`, or `CLOSE_DISABLED`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Sets the action taken when the user requests closing the window. CLOSE_QUIT closes the application, CLOSE_KEY puts K_CLOSE in the input queue, which Inkey() returns with INKEY_GTEVENT in its mask, and CLOSE_DISABLED disables the close action.
 *
 * $SEEALSO$
 * GtGetCloseMode
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   int previous = GtGetCloseMode();

   GtSetCloseMode( CLOSE_KEY );
   printf( "Close mode: %d\n", GtGetCloseMode() );
   GtSetCloseMode( previous );

   return 0;
}
