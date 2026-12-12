/*
 * $DOC$
 * $NAME$
 * WCenter
 *
 * $ONELINER$
 * Center the current window or bring it back into view
 *
 * $SYNTAX$
 * int WCenter( xBool center );
 *
 * $ARGUMENTS$
 * `center` - T puts the window in the middle of the area of `WBoard()`. F only moves it back inside that area.
 *
 * $RETURNS$
 * The number of the current window, 0 for window 0.
 *
 * $DESCRIPTION$
 * Move the current window without changing its size. With F a window that lies partly outside the area of `WBoard()` comes back inside, and a window that is inside stays where it is. Window 0, the screen, does not move.
 *
 * $SEEALSO$
 * WMove, WBoard, WRow, WCol
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 0, 0, 6, 30, T );
   WBox( NULL, 0 );
   DispOutAt( 0, 0, "Press a key to center", NULL );
   Inkey( 0, NIL );

   WCenter( T );
   Inkey( 0, NIL );
   WClose();

   return 0;
}
