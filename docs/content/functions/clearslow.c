/*
 * $DOC$
 * $NAME$
 * ClearSlow
 *
 * $ONELINER$
 * Clear a screen area step by step from the edge to the middle
 *
 * $SYNTAX$
 * const char *ClearSlow( int delay, int top, int left, int bottom, int right, int character );
 *
 * $ARGUMENTS$
 * `delay`     - Pause after each step, in milliseconds. `NIL`, 0 or a negative number is no pause.
 * `top`       - Top row of the area. `NIL` is 0.
 * `left`      - Left column of the area. `NIL` is 0.
 * `bottom`    - Bottom row of the area. `NIL` is `MaxRow()`.
 * `right`     - Right column of the area. `NIL` is `MaxCol()`.
 * `character` - Unicode code point of the fill character. `NIL` is the character of `SetClearB()`.
 *
 * $RETURNS$
 * Always an empty string, as in xBase.
 *
 * $DESCRIPTION$
 * Clear an area as a frame that closes in: first the outer rows and columns, then the next ones, until the middle is reached. The color is always the color of `SetClearA()`. The part of the area outside the screen is left out.
 *
 * The function returns after the last step. The number of steps is about half of the longer side of the area, so on a screen of 80 columns the whole effect takes about 40 times `delay`.
 *
 * $SEEALSO$
 * ClearWin, SetClearA, SetClearB
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   ClearWin( 0, 0, NIL, NIL, ColorToN( "W/B" ), 0x2591 );
   DispOutAt( 2, 2, "Press a key", "W+/B" );
   Inkey( 0, NIL );

   SetClearA( ColorToN( "W/N" ) );
   ClearSlow( 20, NIL, NIL, NIL, NIL, ' ' );
   Inkey( 0, NIL );

   return 0;
}
