/*
 * $DOC$
 * $NAME$
 * MPresent
 *
 * $ONELINER$
 * Determine if a mouse is present
 *
 * $SYNTAX$
 * xBool MPresent( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the active driver reports a mouse, otherwise F.
 *
 * $DESCRIPTION$
 * Ask the active terminal driver whether it provides mouse input. Use the result before relying on mouse coordinates or button state. An interface can continue to use keyboard input on drivers without mouse support.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Mouse available: %s\n", MPresent() ? "yes" : "no" );

   return 0;
}
