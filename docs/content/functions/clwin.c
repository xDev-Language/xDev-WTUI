/*
 * $DOC$
 * $NAME$
 * ClWin
 *
 * $ONELINER$
 * Clear a screen area with spaces in white on black
 *
 * $SYNTAX$
 * const char *ClWin( int top, int left, int bottom, int right );
 *
 * $ARGUMENTS$
 * `top`    - Top row of the area. `NIL` is the cursor row.
 * `left`   - Left column of the area. `NIL` is the cursor column.
 * `bottom` - Bottom row of the area. `NIL` is `MaxRow()`.
 * `right`  - Right column of the area. `NIL` is `MaxCol()`.
 *
 * $RETURNS$
 * Always an empty string, as in xBase.
 *
 * $DESCRIPTION$
 * The short form of `ClearWin()`: the area is filled with spaces in color 7, W/N. The settings of `SetClearA()` and `SetClearB()` are not used. The cursor stays where it is.
 *
 * $SEEALSO$
 * ClearWin, ClEol, SetClearA, SetClearB
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   ClearWin( 0, 0, NIL, NIL, ColorToN( "W/B" ), 0x2591 );
   Inkey( 0, NIL );

   /* From row 5, column 10 to the end of the screen */
   ClWin( 5, 10, NIL, NIL );
   Inkey( 0, NIL );

   return 0;
}
