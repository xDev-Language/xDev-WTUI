/*
 * $DOC$
 * $NAME$
 * GtIsMaximized
 *
 * $ONELINER$
 * Check whether the window is maximized
 *
 * $SYNTAX$
 * xBool GtIsMaximized( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the window is maximized, otherwise F.
 *
 * $DESCRIPTION$
 * Controls maximization of the terminal window through the window manager.
 *
 * $SEEALSO$
 * GtSetMaximized
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Maximized state: %s\n", GtIsMaximized() ? "on" : "off" );

   return 0;
}
