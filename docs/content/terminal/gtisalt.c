/*
 * $DOC$
 * $NAME$
 * GtIsAlt
 *
 * $ONELINER$
 * Check whether an Alt key is held down
 *
 * $SYNTAX$
 * xBool GtIsAlt( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if an Alt key is held down, otherwise F.
 *
 * $DESCRIPTION$
 * Reports the modifier state recorded by the terminal driver. Poll it while processing keyboard events.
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
   puts( "Hold Alt while the terminal waits." );
   Inkey( 3, NIL );
   printf( "Alt state: %s\n", GtIsAlt() ? "on" : "off" );

   return 0;
}
