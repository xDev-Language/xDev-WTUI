/*
 * $DOC$
 * $NAME$
 * GtIsCapsLock
 *
 * $ONELINER$
 * Check whether Caps Lock is on
 *
 * $SYNTAX$
 * xBool GtIsCapsLock( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if Caps Lock is on, otherwise F.
 *
 * $DESCRIPTION$
 * Uses the Caps Lock bit in the driver’s keyboard state. Support for changing the operating-system state depends on the driver.
 *
 * $SEEALSO$
 * GtSetCapsLock
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Caps Lock state: %s\n", GtIsCapsLock() ? "on" : "off" );

   return 0;
}
