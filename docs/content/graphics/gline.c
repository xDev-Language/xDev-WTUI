/*
 * $DOC$
 * $NAME$
 * GLine
 *
 * $ONELINER$
 * Draw a line in pixels
 *
 * $SYNTAX$
 * void GLine( int top, int left, int bottom, int right, int color );
 *
 * $ARGUMENTS$
 * `top`    - the vertical coordinate of the starting pixel.
 * `left`   - the horizontal coordinate of the starting pixel.
 * `bottom` - the vertical coordinate of the ending pixel.
 * `right`  - the horizontal coordinate of the ending pixel.
 * `color`  - is the RGB color returned by `GMakeColor()`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Draws a line between the two supplied points. Either point can come first. The current clip limits which pixels the line can change.
 *
 * $SEEALSO$
 * GDrawMode, GMakeColor, GRect, GSetClip
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   GLine( 20, 20, 150, 300, GMakeColor( 0, 128, 255 ) );

   Inkey( 0, NIL );

   return 0;
}
