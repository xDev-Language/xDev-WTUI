/*
 * $DOC$
 * $NAME$
 * GtSetFullScreen
 *
 * $ONELINER$
 * Change the full-screen mode
 *
 * $SYNTAX$
 * void GtSetFullScreen( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls full-screen mode on drivers that implement it. A mode change can resize the terminal view. Check the resulting state with GtIsFullScreen().
 *
 * $SEEALSO$
 * GtIsFullScreen
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsFullScreen();

   GtSetFullScreen( T );
   printf( "Full Screen state: %s\n", GtIsFullScreen() ? "on" : "off" );
   Inkey( 2, NIL );
   GtSetFullScreen( previous );

   return 0;
}
