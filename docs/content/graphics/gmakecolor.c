/*
 * $DOC$
 * $NAME$
 * GMakeColor
 *
 * $ONELINER$
 * Make a color from red, green and blue
 *
 * $SYNTAX$
 * int GMakeColor( int red, int green, int blue );
 *
 * $ARGUMENTS$
 * `red`   - the red component, clamped to 0 through 255.
 * `green` - the green component, clamped to 0 through 255.
 * `blue`  - the blue component, clamped to 0 through 255.
 *
 * $RETURNS$
 * The color as 0xRRGGBB.
 *
 * $DESCRIPTION$
 * Packs the three components into one RGB value. For example, GMakeColor( 128, 0, 128 ) produces 0x800080. Pass the result to drawing functions such as GPutPixel() or GRect().
 *
 * $SEEALSO$
 * GGetPixel, GPutPixel, GRect
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   GRect( 10, 10, 60, 60, GMakeColor( 128, 0, 128 ), T );

   Inkey( 0, NIL );

   return 0;
}
