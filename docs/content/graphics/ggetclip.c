/*
 * $DOC$
 * $NAME$
 * GGetClip
 *
 * $ONELINER$
 * Get the drawing limit
 *
 * $SYNTAX$
 * void GGetClip( int *top, int *left, int *bottom, int *right );
 *
 * $ARGUMENTS$
 * `top`    - output pointer for the inclusive top pixel coordinate. Pass `NULL` to skip this output.
 * `left`   - output pointer for the inclusive left pixel coordinate. Pass `NULL` to skip this output.
 * `bottom` - output pointer for the inclusive bottom pixel coordinate. Pass `NULL` to skip this output.
 * `right`  - output pointer for the inclusive right pixel coordinate. Pass `NULL` to skip this output.
 *
 * $RETURNS$
 * No return value. All four values are zero when drawing is not limited.
 *
 * $DESCRIPTION$
 * Reads the rectangle set by GSetClip(). The example saves the clip, draws with another one and restores the saved clip.
 *
 * $SEEALSO$
 * GSetClip
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   int top, left, bottom, right;

   GGetClip( &top, &left, &bottom, &right );
   GSetClip( 50, 50, 100, 150 );
   GRect( 0, 0, 200, 300, GMakeColor( 0, 0, 255 ), T );
   GSetClip( top, left, bottom, right );

   Inkey( 0, NIL );

   return 0;
}
