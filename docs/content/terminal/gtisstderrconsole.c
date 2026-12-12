/*
 * $DOC$
 * $NAME$
 * GtIsStdErrConsole
 *
 * $ONELINER$
 * Check whether standard error is routed to the window
 *
 * $SYNTAX$
 * xBool GtIsStdErrConsole( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if standard error is routed to the window, otherwise F.
 *
 * $DESCRIPTION$
 * Controls whether OutErr() writes to the terminal window. With the setting disabled, OutErr() writes to stderr.
 *
 * $SEEALSO$
 * GtSetStdErrConsole
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Std Err Console state: %s\n", GtIsStdErrConsole() ? "on" : "off" );

   return 0;
}
