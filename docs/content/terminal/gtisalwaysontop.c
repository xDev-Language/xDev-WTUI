/*
 * $DOC$
 * $NAME$
 * GtIsAlwaysOnTop
 *
 * $ONELINER$
 * Check whether the window stays above other windows
 *
 * $SYNTAX$
 * xBool GtIsAlwaysOnTop( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the window stays above other windows, otherwise F.
 *
 * $DESCRIPTION$
 * Controls whether the desktop manager keeps the terminal window above ordinary windows.
 *
 * $SEEALSO$
 * GtSetAlwaysOnTop
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Always On Top state: %s\n", GtIsAlwaysOnTop() ? "on" : "off" );

   return 0;
}
