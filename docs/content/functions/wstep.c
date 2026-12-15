/*
 * $DOC$
 * $NAME$
 * WStep
 *
 * $ONELINER$
 * Set the step of moving a window with the arrow keys
 *
 * $SYNTAX$
 * int WStep( int rows, int cols );
 *
 * $ARGUMENTS$
 * `rows` - Rows that the Up and Down keys move a window, 1 to 6. A larger number is 6.
 * `cols` - Columns that the Left and Right keys move a window, 1 to 20. A larger number is 20.
 *
 * $RETURNS$
 * 0, or -1 when a window is open or a step is less than 1.
 *
 * $DESCRIPTION$
 * Set how far one arrow key moves the current window while Scroll Lock is on, see `WSetMove()`. At the start the step is 2 rows and 5 columns. The step can be changed only while no window is open.
 *
 * For fine placement press two opposite arrow keys one after the other: from then on the window moves by 1.
 *
 * $SEEALSO$
 * WSetMove, WMove, WMode
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WStep( 1, 2 );

   WOpen( 5, 10, 12, 50, T );
   WBox( NULL, 0 );
   DispOutAt( 0, 0, "Scroll Lock and the arrows move me", NULL );
   DispOutAt( 1, 0, "Esc ends", NULL );

   while( Inkey( 0, NIL ) != 27 )
      ;

   WClose();

   return 0;
}
