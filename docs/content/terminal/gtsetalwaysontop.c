/*
 * $DOC$
 * $NAME$
 * GtSetAlwaysOnTop
 *
 * $ONELINER$
 * Change whether the window stays above other windows
 *
 * $SYNTAX$
 * void GtSetAlwaysOnTop( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls whether the desktop manager keeps the terminal window above ordinary windows. Check the resulting state with GtIsAlwaysOnTop().
 *
 * $SEEALSO$
 * GtIsAlwaysOnTop
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsAlwaysOnTop();

   GtSetAlwaysOnTop( T );
   printf( "Always On Top state: %s\n", GtIsAlwaysOnTop() ? "on" : "off" );
   Inkey( 2, NIL );
   GtSetAlwaysOnTop( previous );

   return 0;
}
