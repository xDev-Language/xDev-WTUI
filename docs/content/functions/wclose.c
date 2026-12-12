/*
 * $DOC$
 * $NAME$
 * WClose
 *
 * $ONELINER$
 * Close the current window
 *
 * $SYNTAX$
 * int WClose( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The number of the window that is current after the call, 0 when no window is left.
 *
 * $DESCRIPTION$
 * Close the current window and show again what it covered. The open window with the highest number becomes the current one. When the current window is window 0, the screen, nothing is closed.
 *
 * $SEEALSO$
 * WOpen, WAClose, WSelect
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DispOutAt( 2, 2, "This text is under the window", NULL );
   WOpen( 1, 10, 6, 40, T );
   WBox( NULL, 1 );
   DispOutAt( 0, 0, "Press a key to close", NULL );
   Inkey( 0, NIL );

   WClose();
   Inkey( 0, NIL );

   return 0;
}
