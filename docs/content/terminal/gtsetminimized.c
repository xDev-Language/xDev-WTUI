/*
 * $DOC$
 * $NAME$
 * GtSetMinimized
 *
 * $ONELINER$
 * Minimize or restore the terminal window
 *
 * $SYNTAX$
 * void GtSetMinimized( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls minimization of the terminal window through the window manager. Check the resulting state with GtIsMinimized().
 *
 * $SEEALSO$
 * GtIsMinimized
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsMinimized();

   GtSetMinimized( T );
   printf( "Minimized state: %s\n", GtIsMinimized() ? "on" : "off" );
   Inkey( 2, NIL );
   GtSetMinimized( previous );

   return 0;
}
