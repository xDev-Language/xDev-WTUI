/*
 * $DOC$
 * $NAME$
 * GRect
 *
 * $ONELINER$
 * Draw a rectangle in pixels
 *
 * $SYNTAX$
 * void GRect( int top, int left, int bottom, int right, int color, xBool filled );
 *
 * $ARGUMENTS$
 * `top`    - the inclusive top pixel coordinate.
 * `left`   - the inclusive left pixel coordinate.
 * `bottom` - the inclusive bottom pixel coordinate.
 * `right`  - the inclusive right pixel coordinate.
 * `color`  - is the RGB color returned by `GMakeColor()`.
 * `filled` - selects a filled rectangle with `T`, or an outline with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Draws an axis-aligned rectangle within the current clip. Use a filled rectangle to paint the interior, or an outline to leave the existing interior visible.
 *
 * $SEEALSO$
 * GEllipse, GFloodFill, GMakeColor, GSetClip
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   GRect( 40, 40, 120, 200, GMakeColor( 255, 200, 0 ), T );
   GRect( 40, 40, 120, 200, GMakeColor( 255, 255, 255 ), F );

   Inkey( 0, NIL );

   return 0;
}
