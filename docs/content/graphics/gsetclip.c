/*
 * $DOC$
 * $NAME$
 * GSetClip
 *
 * $ONELINER$
 * Limit drawing to a rectangle
 *
 * $SYNTAX$
 * void GSetClip( int top, int left, int bottom, int right );
 *
 * $ARGUMENTS$
 * `top`    - the inclusive top pixel coordinate. Set all four coordinates to 0 to restore the full-window clip.
 * `left`   - the inclusive left pixel coordinate.
 * `bottom` - the inclusive bottom pixel coordinate.
 * `right`  - the inclusive right pixel coordinate.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Limits subsequent pixel drawing to the selected rectangle. The driver orders the two corners by their horizontal and vertical coordinates. The clip stays in effect until another GSetClip() call replaces it or resets it.
 *
 * $SEEALSO$
 * GEllipse, GFloodFill, GGetClip, GLine, GPutPixel, GRect
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   GSetClip( 50, 50, 100, 150 );
   GRect( 0, 0, 200, 300, GMakeColor( 0, 0, 255 ), T );
   GSetClip( 0, 0, 0, 0 );

   Inkey( 0, NIL );

   return 0;
}
