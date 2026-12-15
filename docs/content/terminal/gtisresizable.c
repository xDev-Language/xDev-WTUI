/*
 * $DOC$
 * $NAME$
 * GtIsResizable
 *
 * $ONELINER$
 * Check whether the window is resizable
 *
 * $SYNTAX$
 * xBool GtIsResizable( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the window is resizable, otherwise F.
 *
 * $DESCRIPTION$
 * Controls interactive resizing through the window manager.
 *
 * $SEEALSO$
 * GtSetResizable
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Resizable state: %s\n", GtIsResizable() ? "on" : "off" );

   return 0;
}
