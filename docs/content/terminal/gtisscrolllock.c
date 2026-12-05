/*
 * $DOC$
 * $NAME$
 * GtIsScrollLock
 *
 * $ONELINER$
 * Check whether Scroll Lock is on
 *
 * $SYNTAX$
 * xBool GtIsScrollLock( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if Scroll Lock is on, otherwise F.
 *
 * $DESCRIPTION$
 * Uses the Scroll Lock bit in the driver’s keyboard state. System-level changes depend on driver support.
 *
 * $SEEALSO$
 * GtSetScrollLock
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Scroll Lock state: %s\n", GtIsScrollLock() ? "on" : "off" );

   return 0;
}
