/*
 * $DOC$
 * $NAME$
 * GtSetNumLock
 *
 * $ONELINER$
 * Change the Num Lock state
 *
 * $SYNTAX$
 * void GtSetNumLock( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Uses the Num Lock bit in the driver’s keyboard state. System-level changes depend on driver support. Check the resulting state with GtIsNumLock().
 *
 * $SEEALSO$
 * GtIsNumLock
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsNumLock();

   GtSetNumLock( T );
   printf( "Num Lock state: %s\n", GtIsNumLock() ? "on" : "off" );
   GtSetNumLock( previous );

   return 0;
}
