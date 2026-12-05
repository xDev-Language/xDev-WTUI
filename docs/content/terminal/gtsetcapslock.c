/*
 * $DOC$
 * $NAME$
 * GtSetCapsLock
 *
 * $ONELINER$
 * Change the Caps Lock state
 *
 * $SYNTAX$
 * void GtSetCapsLock( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Uses the Caps Lock bit in the driver’s keyboard state. Support for changing the operating-system state depends on the driver. Check the resulting state with GtIsCapsLock().
 *
 * $SEEALSO$
 * GtIsCapsLock
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsCapsLock();

   GtSetCapsLock( T );
   printf( "Caps Lock state: %s\n", GtIsCapsLock() ? "on" : "off" );
   GtSetCapsLock( previous );

   return 0;
}
