/*
 * $DOC$
 * $NAME$
 * WMode
 *
 * $ONELINER$
 * Choose the screen borders that a moved window may cross
 *
 * $SYNTAX$
 * int WMode( int top, int left, int bottom, int right );
 *
 * $ARGUMENTS$
 * `top`    - T lets a window cross the top border, F forbids it, `NIL` keeps the setting.
 * `left`   - The same for the left border.
 * `bottom` - The same for the bottom border.
 * `right`  - The same for the right border.
 *
 * $RETURNS$
 * Always 0.
 *
 * $DESCRIPTION$
 * Set, border by border, whether `WMove()` and moving with the arrow keys may push a window partly out of the area of `WBoard()`. At the start all four borders are closed and a window always stays whole inside the area.
 *
 * $SEEALSO$
 * WMove, WBoard, WSetMove
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WMode( NIL, NIL, T, T );

   WOpen( 2, 2, 10, 40, T );
   WBox( NULL, 0 );
   DispOutAt( 0, 0, "Press a key", NULL );
   Inkey( 0, NIL );

   /* Now the window may leave the screen at the bottom and at the right */
   WMove( MaxRow() - 3, MaxCol() - 20 );
   Inkey( 0, NIL );
   WClose();

   return 0;
}
