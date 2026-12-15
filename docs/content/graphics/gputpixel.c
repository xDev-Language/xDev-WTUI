/*
 * $DOC$
 * $NAME$
 * GPutPixel
 *
 * $ONELINER$
 * Draw a pixel
 *
 * $SYNTAX$
 * void GPutPixel( int y, int x, int color );
 *
 * $ARGUMENTS$
 * `y`     - the vertical coordinate of the pixel.
 * `x`     - the horizontal coordinate of the pixel.
 * `color` - is the RGB color returned by `GMakeColor()`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Draws a single pixel within the current clip. The example uses every other horizontal coordinate to create a dotted line.
 *
 * $SEEALSO$
 * GDrawMode, GGetPixel, GLine, GMakeColor, GSetClip
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   int white = GMakeColor( 255, 255, 255 );

   for( int x = 0; x < 200; x += 2 )
      GPutPixel( 50, x, white );

   Inkey( 0, NIL );

   return 0;
}
