/*
 * $DOC$
 * $NAME$
 * WMove
 *
 * $ONELINER$
 * Move the current window
 *
 * $SYNTAX$
 * int WMove( int top, int left );
 *
 * $ARGUMENTS$
 * `top`  - New screen row of the top edge. `NIL` keeps the row.
 * `left` - New screen column of the left edge. `NIL` keeps the column.
 *
 * $RETURNS$
 * The number of the current window, 0 for window 0.
 *
 * $DESCRIPTION$
 * Move the current window to a new place on the screen. The size and the contents stay. The window is kept inside the area of `WBoard()`, except across the borders that `WMode()` has opened. Window 0, the screen, does not move.
 *
 * $SEEALSO$
 * WCenter, WMode, WBoard, WSetMove
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 2, 2, 8, 30, T );
   WBox( NULL, 0 );
   DispOutAt( 0, 0, "Press a key to move", NULL );
   Inkey( 0, NIL );

   WMove( 10, 40 );
   Inkey( 0, NIL );
   WClose();

   return 0;
}
