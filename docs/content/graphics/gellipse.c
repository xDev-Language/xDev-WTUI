/*
 * $DOC$
 * $NAME$
 * GEllipse
 *
 * $ONELINER$
 * Draw an ellipse or a circle in pixels
 *
 * $SYNTAX$
 * void GEllipse( int y, int x, int radiusY, int radiusX, int color, xBool filled );
 *
 * $ARGUMENTS$
 * `y`       - the vertical coordinate of the center in pixels.
 * `x`       - the horizontal coordinate of the center in pixels.
 * `radiusY` - the vertical radius in pixels.
 * `radiusX` - the horizontal radius in pixels.
 * `color`   - is the RGB color returned by `GMakeColor()`.
 * `filled`  - selects the interior and outline with `T`, or just the outline with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Draws a circle when the radii are equal. A zero radius flattens the ellipse to a line, and a negative radius skips the drawing. The current clipping rectangle limits the affected pixels.
 *
 * $SEEALSO$
 * GLine, GMakeColor, GRect, GSetClip
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   GEllipse( 100, 160, 60, 60, GMakeColor( 0, 160, 0 ), T );
   GEllipse( 100, 160, 40, 120, GMakeColor( 200, 0, 0 ), F );

   Inkey( 0, NIL );

   return 0;
}
