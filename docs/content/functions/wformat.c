/*
 * $DOC$
 * $NAME$
 * WFormat
 *
 * $ONELINER$
 * Change the margins of the current window
 *
 * $SYNTAX$
 * int WFormat( int top, int left, int bottom, int right );
 *
 * $ARGUMENTS$
 * `top`    - Rows to add to the top margin. `NIL` is 0.
 * `left`   - Columns to add to the left margin. `NIL` is 0.
 * `bottom` - Rows to add to the bottom margin. `NIL` is 0.
 * `right`  - Columns to add to the right margin. `NIL` is 0.
 *
 * $RETURNS$
 * The number of the current window. -1 when no cell would be left. 0 for window 0, which has no margins.
 *
 * $DESCRIPTION$
 * The formatted area is the part of a window inside its margins. Output, the cursor and clearing work only there, and row 0, column 0 is its top left cell. A positive value makes the area smaller, a negative one larger, at most up to the edge of the window. With all four arguments `NIL` the margins are removed.
 *
 * `WBox()` uses the same margins to protect its frame.
 *
 * $SEEALSO$
 * WBox, WFRow, WFCol, WFLastRow, WFLastCol
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 3, 5, 14, 50, T );
   WBox( NULL, 0 );

   /* One more free column at each side, and a row at the bottom for a hint */
   WFormat( 0, 1, 1, 1 );
   DispOutAt( 0, 0, "Text starts one column from the frame", NULL );

   Inkey( 0, NIL );
   WClose();

   return 0;
}
