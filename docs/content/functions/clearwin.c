/*
 * $DOC$
 * $NAME$
 * ClearWin
 *
 * $ONELINER$
 * Clear a screen area with a color and a character
 *
 * $SYNTAX$
 * const char *ClearWin( int top, int left, int bottom, int right, int color, int character );
 *
 * $ARGUMENTS$
 * `top`       - Top row of the area. `NIL` is the cursor row.
 * `left`      - Left column of the area. `NIL` is the cursor column.
 * `bottom`    - Bottom row of the area. `NIL` is `MaxRow()`.
 * `right`     - Right column of the area. `NIL` is `MaxCol()`.
 * `color`     - Color number, 0 to 255, for example `ColorToN( "W/B" )`. `NIL` is the color of `SetClearA()`.
 * `character` - Unicode code point of the fill character. `NIL` is the character of `SetClearB()`.
 *
 * $RETURNS$
 * Always an empty string, as in xBase.
 *
 * $DESCRIPTION$
 * Fill an area with one character in one color. The cursor stays where it is. Coordinates outside the screen are moved to its edge. In a window the coordinates belong to its formatted area.
 *
 * $SEEALSO$
 * ClWin, ClearEol, ClearSlow, SetClearA, SetClearB
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   /* A light shade in white on blue over the whole screen */
   ClearWin( 0, 0, NIL, NIL, ColorToN( "W/B" ), 0x2591 );

   /* A plain red block in the middle */
   ClearWin( 5, 20, 10, 60, ColorToN( "W+/R" ), ' ' );
   DispOutAt( 7, 30, "ClearWin()", "W+/R" );

   Inkey( 0, NIL );

   return 0;
}
