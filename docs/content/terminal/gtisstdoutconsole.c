/*
 * $DOC$
 * $NAME$
 * GtIsStdOutConsole
 *
 * $ONELINER$
 * Check whether standard output is routed to the window
 *
 * $SYNTAX$
 * xBool GtIsStdOutConsole( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if standard output is routed to the window, otherwise F.
 *
 * $DESCRIPTION$
 * Controls whether OutStd() writes to the terminal window. With the setting disabled, OutStd() writes to stdout.
 *
 * $SEEALSO$
 * GtSetStdOutConsole
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Std Out Console state: %s\n", GtIsStdOutConsole() ? "on" : "off" );

   return 0;
}
