/*
 * $DOC$
 * $NAME$
 * MSetClip
 *
 * $ONELINER$
 * Define the region that holds the mouse pointer, in cells or in pixels
 *
 * $SYNTAX$
 * MouseClip MSetClip( int top, int left, int bottom, int right, int mode );
 *
 * $ARGUMENTS$
 * `top`    - Top row of the region, or x1 in pixels with `LLM_COOR_GRAPH`. `NIL` is the edge of the screen.
 * `left`   - Left column of the region, or y1 in pixels with `LLM_COOR_GRAPH`. `NIL` is the edge of the screen.
 * `bottom` - Bottom row of the region, or x2 in pixels with `LLM_COOR_GRAPH`. `NIL` is the edge of the screen.
 * `right`  - Right column of the region, or y2 in pixels with `LLM_COOR_GRAPH`. `NIL` is the edge of the screen.
 * `mode`   - `LLM_COOR_TEXT` or `NIL` for rows and columns, `LLM_COOR_GRAPH` for pixels.
 *
 * $RETURNS$
 * A `MouseClip` structure with the region that was set before the call.
 *
 * $DESCRIPTION$
 * The pointer cannot leave the region: it stops at the edge and stays visible. `MSetClip()` sets the same region as `MSetBounds()` and adds two things: coordinates in pixels and the region before the call as the result. At the start the region is the whole screen. Four `NIL` take the region away.
 *
 * Mind the order of the arguments in pixels: x1, y1, x2, y2, so the horizontal coordinate comes first. A cell is `GtGetFontWidth()` pixels wide and `GtGetFontSize()` pixels high, 8 by 16 in a terminal. Pixels are turned into cells, so the region always consists of whole cells.
 *
 * The fields of the result are `x1`, `y1`, `x2` and `y2` for the region in pixels, `top`, `left`, `bottom` and `right` for the same region in rows and columns, and `coorType`, which tells how the region was given the last time: `LLM_COOR_TEXT` or `LLM_COOR_GRAPH`. To bring a region back, pass its `top`, `left`, `bottom` and `right` with `LLM_COOR_TEXT`.
 *
 * The constants `LLM_...` are in `xdev-llibg.h`.
 *
 * $SEEALSO$
 * MSetBounds, MState, MSaveState, MSetPos, GtGetFontWidth, GtGetFontSize
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-llibg.h"

int main( void )
{
   MouseClip old = MSetClip( 5, 10, 15, 60, LLM_COOR_TEXT );

   MShow();
   DispOutAt( 2, 4, "The pointer stays in rows 5-15, columns 10-60. Press a key.", NULL );
   Inkey( 0, NIL );
   MSetClip( old.top, old.left, old.bottom, old.right, LLM_COOR_TEXT );

   return 0;
}
