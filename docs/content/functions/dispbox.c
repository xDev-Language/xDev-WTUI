/*
 * $DOC$
 * $NAME$
 * DispBox
 *
 * $ONELINER$
 * Display a box on the screen
 *
 * $SYNTAX$
 * void DispBox( int top, int left, int bottom, int right, const char *frame, const char *color );
 *
 * $ARGUMENTS$
 * `top`    - Zero-based row of the top edge, inclusive.
 * `left`   - Zero-based column of the left edge, inclusive.
 * `bottom` - Zero-based row of the bottom edge, inclusive.
 * `right`  - Zero-based column of the right edge, inclusive.
 * `frame`  - A frame string such as B_DOUBLE from xdev-wtui-box.h, or NULL for a single-line frame.
 * `color`  - Color string for this call, or NULL to use the current color.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Draw a rectangle using inclusive screen coordinates. For a custom UTF-8 frame, give the eight border characters clockwise starting at the upper-left corner. A ninth character fills the interior. An eight-character frame preserves the interior cells.
 *
 * A `NULL` frame uses single lines. Use `B_DOUBLE` or another constant from `xdev-wtui-box.h` for a different border. The color supplied to the call is temporary. Use `SetPos()` and `DispOut()` to place your own text inside the frame.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-wtui-box.h"

int main( void )
{
   DispBox( 1, 1, 10, 10, B_DOUBLE, "BG+/B" );

   Inkey( 0, NIL );

   return 0;
}
