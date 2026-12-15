/*
 * $DOC$
 * $NAME$
 * GtIsMinimized
 *
 * $ONELINER$
 * Check whether the window is minimized
 *
 * $SYNTAX$
 * xBool GtIsMinimized( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the window is minimized, otherwise F.
 *
 * $DESCRIPTION$
 * Controls minimization of the terminal window through the window manager.
 *
 * $SEEALSO$
 * GtSetMinimized
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Minimized state: %s\n", GtIsMinimized() ? "on" : "off" );

   return 0;
}
