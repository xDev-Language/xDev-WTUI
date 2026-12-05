/*
 * $DOC$
 * $NAME$
 * GtIsShift
 *
 * $ONELINER$
 * Check whether a Shift key is held down
 *
 * $SYNTAX$
 * xBool GtIsShift( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if a Shift key is held down, otherwise F.
 *
 * $DESCRIPTION$
 * Reports the Shift modifier state recorded by the driver. Poll it while processing keyboard events.
 *
 * $SEEALSO$
 * GtKeyChar
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( "Hold Shift while the terminal waits." );
   Inkey( 3, NIL );
   printf( "Shift state: %s\n", GtIsShift() ? "on" : "off" );

   return 0;
}
