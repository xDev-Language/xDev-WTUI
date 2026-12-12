/*
 * $DOC$
 * $NAME$
 * GtSetMaximized
 *
 * $ONELINER$
 * Maximize or restore the terminal window
 *
 * $SYNTAX$
 * void GtSetMaximized( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls maximization of the terminal window through the window manager. Check the resulting state with GtIsMaximized().
 *
 * $SEEALSO$
 * GtIsMaximized
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsMaximized();

   GtSetMaximized( T );
   printf( "Maximized state: %s\n", GtIsMaximized() ? "on" : "off" );
   Inkey( 2, NIL );
   GtSetMaximized( previous );

   return 0;
}
