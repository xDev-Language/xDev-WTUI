/*
 * $DOC$
 * $NAME$
 * Scroll
 *
 * $ONELINER$
 * Scroll a screen region up or down, right or left
 *
 * $SYNTAX$
 * void Scroll( int top, int left, int bottom, int right, int rows, int cols );
 *
 * $ARGUMENTS$
 * `top`    - Inclusive, zero-based top row. `NIL` uses the top screen boundary.
 * `left`   - Inclusive, zero-based left column. `NIL` uses the left screen boundary.
 * `bottom` - Inclusive, zero-based bottom row. `NIL` uses the bottom screen boundary.
 * `right`  - Inclusive, zero-based right column. `NIL` uses the right screen boundary.
 * `rows`   - Positive moves content up, negative moves it down.
 * `cols`   - Positive moves content left, negative moves it right. For either offset, NIL means zero.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Move existing cells within the rectangle. Positive row and column offsets move content up and left, respectively. Negative offsets move it down and right. Newly uncovered cells are filled with spaces in the current color. With both offsets zero, the entire rectangle is cleared.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   SetPos( 2, 2 );
   DispOut( "This line will move up.", NULL );
   Inkey( 0, NIL );
   Scroll( 1, 1, 5, 30, 1, 0 );

   Inkey( 0, NIL );

   return 0;
}
