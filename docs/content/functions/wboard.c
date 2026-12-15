/*
 * $DOC$
 * $NAME$
 * WBoard
 *
 * $ONELINER$
 * Set the area of the screen that windows may use
 *
 * $SYNTAX$
 * int WBoard( int top, int left, int bottom, int right );
 *
 * $ARGUMENTS$
 * `top`    - Top row of the area. `NIL` is 0.
 * `left`   - Left column of the area. `NIL` is 0.
 * `bottom` - Bottom row of the area. `NIL` is `MaxRow()`.
 * `right`  - Right column of the area. `NIL` is `MaxCol()`.
 *
 * $RETURNS$
 * 0, or -1 when a window is open or the coordinates are wrong.
 *
 * $DESCRIPTION$
 * Limit the part of the screen where windows are visible and where `WMove()` and `WCenter()` keep them, for example to leave a menu row and a status row free. With all four arguments `NIL` the area is the whole screen again. The area can be changed only while no window is open.
 *
 * $SEEALSO$
 * WMode, WMove, WCenter
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DispOutAt( 0, 0, " File  Edit  Help", "N/W" );
   DispOutAt( MaxRow(), 0, " Status row", "N/W" );
   WBoard( 1, 0, MaxRow() - 1, MaxCol() );

   WOpen( 0, 5, 8, 45, T );
   WBox( NULL, 0 );
   WCenter( T );
   DispOutAt( 0, 0, "Centered between the two rows", NULL );

   Inkey( 0, NIL );
   WClose();

   return 0;
}
