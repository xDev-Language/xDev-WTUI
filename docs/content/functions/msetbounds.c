/*
 * $DOC$
 * $NAME$
 * MSetBounds
 *
 * $ONELINER$
 * Set screen boundaries for the mouse cursor
 *
 * $SYNTAX$
 * void MSetBounds( int top, int left, int bottom, int right );
 *
 * $ARGUMENTS$
 * `top`    - Uppermost row for the mouse, counted from zero. `NIL` uses 0.
 * `left`   - Leftmost column for the mouse, counted from zero. `NIL` uses 0.
 * `bottom` - Lowest row for the mouse. `NIL` uses the bottom edge of the screen.
 * `right`  - Rightmost column for the mouse. `NIL` uses the right edge of the screen.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Restrict the mouse to a region of the screen. `MRow()`, `MCol()`, `MSetPos()` and a click on an `Alert()` option hold the position inside the region, so a click outside it lands on its nearest edge. Coordinates beyond the screen are cut to the screen, and a top below the bottom (or a left past the right) is swapped.
 *
 * A bottom or right on the edge of the screen keeps following the edge when the screen changes size, for example after `SetMode()` or when the user resizes the window. A region of the whole screen, `MSetBounds( NIL, NIL, NIL, NIL )` or `MSetBounds( 0, 0, MaxRow(), MaxCol() )`, removes the restriction; this is the state at startup.
 *
 * The region is kept by the library: the pointer of the operating system itself is not caught, so it can still leave the region and the window.
 *
 * $SEEALSO$
 * MSaveState, MRestState, MRow, MCol, MSetPos
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   MSetBounds( 5, 10, 15, 60 );
   MSetPos( 0, 0 );
   printf( "Mouse position: %d, %d\n", MRow(), MCol() );
   MSetBounds( NIL, NIL, NIL, NIL );

   return 0;
}
