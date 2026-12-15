/*
 * $DOC$
 * $NAME$
 * GFloodFill
 *
 * $ONELINER$
 * Fill an area of one color
 *
 * $SYNTAX$
 * void GFloodFill( int y, int x, int color );
 *
 * $ARGUMENTS$
 * `y`     - the vertical coordinate of the starting pixel.
 * `x`     - the horizontal coordinate of the starting pixel.
 * `color` - is the RGB color used to fill the area.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Fills contiguous pixels of the starting color within the current clip. The fill proceeds through horizontal and vertical neighbors and stops at pixels of a different color. Place the starting pixel inside a closed outline to fill its interior.
 *
 * $SEEALSO$
 * GGetPixel, GMakeColor, GRect, GSetClip
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   GRect( 20, 20, 100, 100, GMakeColor( 255, 255, 255 ), F );
   GFloodFill( 50, 50, GMakeColor( 0, 200, 200 ) );

   Inkey( 0, NIL );

   return 0;
}
