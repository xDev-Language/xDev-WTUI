/*
 * $DOC$
 * $NAME$
 * GtSetScrollLock
 *
 * $ONELINER$
 * Change the Scroll Lock state
 *
 * $SYNTAX$
 * void GtSetScrollLock( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Uses the Scroll Lock bit in the driver’s keyboard state. System-level changes depend on driver support. Check the resulting state with GtIsScrollLock().
 *
 * $SEEALSO$
 * GtIsScrollLock
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsScrollLock();

   GtSetScrollLock( T );
   printf( "Scroll Lock state: %s\n", GtIsScrollLock() ? "on" : "off" );
   GtSetScrollLock( previous );

   return 0;
}
