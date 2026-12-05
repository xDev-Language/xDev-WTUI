/*
 * $DOC$
 * $NAME$
 * GtIsMouse
 *
 * $ONELINER$
 * Check whether the terminal accepts mouse input
 *
 * $SYNTAX$
 * xBool GtIsMouse( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the terminal accepts mouse input, otherwise F.
 *
 * $DESCRIPTION$
 * Controls the driver’s mouse input setting. Use MPresent() to query mouse availability.
 *
 * $SEEALSO$
 * GtSetMouse
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Mouse state: %s\n", GtIsMouse() ? "on" : "off" );

   return 0;
}
