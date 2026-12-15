/*
 * $DOC$
 * $NAME$
 * GtSetMouse
 *
 * $ONELINER$
 * Enable or disable mouse input
 *
 * $SYNTAX$
 * void GtSetMouse( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls the driver’s mouse input setting. Use MPresent() to query mouse availability. Check the resulting state with GtIsMouse().
 *
 * $SEEALSO$
 * GtIsMouse
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsMouse();

   GtSetMouse( T );
   printf( "Mouse state: %s\n", GtIsMouse() ? "on" : "off" );
   GtSetMouse( previous );

   return 0;
}
