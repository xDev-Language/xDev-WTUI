/*
 * $DOC$
 * $NAME$
 * GtSetAltEnter
 *
 * $ONELINER$
 * Configure the Alt+Enter full-screen shortcut
 *
 * $SYNTAX$
 * void GtSetAltEnter( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls the driver’s full-screen keyboard shortcut. Check the resulting state with GtIsAltEnter().
 *
 * $SEEALSO$
 * GtIsAltEnter
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsAltEnter();

   GtSetAltEnter( T );
   printf( "Alt Enter state: %s\n", GtIsAltEnter() ? "on" : "off" );
   GtSetAltEnter( previous );

   return 0;
}
