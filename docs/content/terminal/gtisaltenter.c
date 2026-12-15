/*
 * $DOC$
 * $NAME$
 * GtIsAltEnter
 *
 * $ONELINER$
 * Check whether Alt+Enter toggles full screen
 *
 * $SYNTAX$
 * xBool GtIsAltEnter( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if Alt+Enter toggles full screen, otherwise F.
 *
 * $DESCRIPTION$
 * Controls the driver’s full-screen keyboard shortcut.
 *
 * $SEEALSO$
 * GtSetAltEnter
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Alt Enter state: %s\n", GtIsAltEnter() ? "on" : "off" );

   return 0;
}
