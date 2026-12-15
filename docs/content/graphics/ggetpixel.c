/*
 * $DOC$
 * $NAME$
 * GGetPixel
 *
 * $ONELINER$
 * Get the color of a pixel
 *
 * $SYNTAX$
 * int GGetPixel( int y, int x );
 *
 * $ARGUMENTS$
 * `y` - the vertical coordinate of the pixel.
 * `x` - the horizontal coordinate of the pixel.
 *
 * $RETURNS$
 * The color as 0xRRGGBB, or 0 outside the drawing area. Black also has the value 0.
 *
 * $DESCRIPTION$
 * Reads a pixel from the window. It can read a pixel inside the window even when a clipping rectangle limits drawing to another region.
 *
 * $SEEALSO$
 * GMakeColor, GPutPixel, GSetClip
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   GPutPixel( 10, 10, GMakeColor( 255, 0, 0 ) );
   QOutF( "Color: %06X", ( unsigned int )GGetPixel( 10, 10 ) );

   Inkey( 0, NIL );

   return 0;
}
