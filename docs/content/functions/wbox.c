/*
 * $DOC$
 * $NAME$
 * WBox
 *
 * $ONELINER$
 * Draw a frame around the current window
 *
 * $SYNTAX$
 * int WBox( const char *frame, int frameType );
 *
 * $ARGUMENTS$
 * `frame`     - Up to nine UTF-8 characters: the corners and the lines clockwise from the top left corner, the ninth one fills the window. `NULL` or `""` uses `frameType`.
 * `frameType` - One of the frames described below, 0 to 15. `NIL` is 0.
 *
 * $RETURNS$
 * The number of the current window. -1 when its formatted area has fewer than 3 rows or 3 columns.
 *
 * $DESCRIPTION$
 * Draw a frame on the edge of the formatted area of the current window. The frame then becomes a margin: the formatted area is one row and one column smaller on each side, and the cursor goes to its row 0, column 0. In window 0 the frame goes around the screen and nothing else changes.
 *
 * Frame type 0 is a double line, 1 a single line, 2 a double top and bottom with single sides, 3 a single top and bottom with double sides. Types 8 to 11 are the same four frames made of block characters.
 *
 * Types 0 to 3 and 8 to 11 also fill the window with the character of `SetClearB()`. Add 4 to a type to keep the contents of the window.
 *
 * $SEEALSO$
 * WOpen, WFormat, SetClearB
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 3, 5, 10, 40, T );
   WBox( NULL, 1 );
   DispOutAt( 0, 0, "Single line", NULL );

   WOpen( 8, 20, 15, 60, T );
   WBox( "+-+|+-+| ", NIL );
   DispOutAt( 0, 0, "A frame of own characters", NULL );

   Inkey( 0, NIL );
   WAClose();

   return 0;
}
