/*
 * $DOC$
 * $NAME$
 * GtIsNumLock
 *
 * $ONELINER$
 * Check whether Num Lock is on
 *
 * $SYNTAX$
 * xBool GtIsNumLock( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if Num Lock is on, otherwise F.
 *
 * $DESCRIPTION$
 * Uses the Num Lock bit in the driver’s keyboard state. System-level changes depend on driver support.
 *
 * $SEEALSO$
 * GtSetNumLock
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Num Lock state: %s\n", GtIsNumLock() ? "on" : "off" );

   return 0;
}
