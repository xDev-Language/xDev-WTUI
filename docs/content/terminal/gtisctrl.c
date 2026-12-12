/*
 * $DOC$
 * $NAME$
 * GtIsCtrl
 *
 * $ONELINER$
 * Check whether a Ctrl key is held down
 *
 * $SYNTAX$
 * xBool GtIsCtrl( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if a Ctrl key is held down, otherwise F.
 *
 * $DESCRIPTION$
 * Reports the Ctrl modifier state recorded by the driver. Poll it while processing keyboard events.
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
   puts( "Hold Ctrl while the terminal waits." );
   Inkey( 3, NIL );
   printf( "Ctrl state: %s\n", GtIsCtrl() ? "on" : "off" );

   return 0;
}
