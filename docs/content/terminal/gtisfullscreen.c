/*
 * $DOC$
 * $NAME$
 * GtIsFullScreen
 *
 * $ONELINER$
 * Check whether the window is full screen
 *
 * $SYNTAX$
 * xBool GtIsFullScreen( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the window is full screen, otherwise F.
 *
 * $DESCRIPTION$
 * Controls full-screen mode on drivers that implement it. A mode change can resize the terminal view.
 *
 * $SEEALSO$
 * GtSetFullScreen
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Full Screen state: %s\n", GtIsFullScreen() ? "on" : "off" );

   return 0;
}
