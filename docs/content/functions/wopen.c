/*
 * $DOC$
 * $NAME$
 * WOpen
 *
 * $ONELINER$
 * Open a new window
 *
 * $SYNTAX$
 * int WOpen( int top, int left, int bottom, int right, xBool clear );
 *
 * $ARGUMENTS$
 * `top`    - Screen row of the top edge of the window, zero-based.
 * `left`   - Screen column of the left edge.
 * `bottom` - Screen row of the bottom edge.
 * `right`  - Screen column of the right edge.
 * `clear`  - T clears the window with the current color. F keeps what the screen shows under it.
 *
 * $RETURNS$
 * The number of the new window, 1 to 255. -1 when a coordinate is `NIL`, `bottom` is above `top`, `right` is left of `left`, or 255 windows are open.
 *
 * $DESCRIPTION$
 * Open a window over a part of the screen and make it the current window, on top of the others. The window gets the lowest free number and takes the colors and the cursor shape of the window that was current. It may lie partly or wholly outside the screen.
 *
 * Output now goes to the new window, and row 0, column 0 is its top left cell. Window 0 is the screen itself. A cleared window is filled with the character of `SetClearB()`. A window with a shadow is always cleared, see `WSetShadow()`.
 *
 * $SEEALSO$
 * WClose, WSelect, WBox, WSetShadow, SetClearB
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   int window = WOpen( 5, 10, 12, 50, T );

   WBox( NULL, 0 );
   DispOutAt( 0, 1, "Row 0 of the window", NULL );
   DispOutF( NULL, ", number %d", window );
   Inkey( 0, NIL );
   WClose();

   return 0;
}
