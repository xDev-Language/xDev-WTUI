/*
 * $DOC$
 * $NAME$
 * GtGetMouseXY
 *
 * $ONELINER$
 * Get the mouse position in pixels
 *
 * $SYNTAX$
 * void GtGetMouseXY( int *x, int *y );
 *
 * $ARGUMENTS$
 * `x` - points to an integer that receives the horizontal coordinate relative to the terminal window.
 * `y` - points to an integer that receives the vertical coordinate relative to the terminal window.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Use MCol() and MRow() when you need the position in text cells.
 *
 * $SEEALSO$
 * MCol, MRow, GtSetMouse
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   int x, y;

   puts( "Move the mouse over the terminal." );
   Inkey( 3, NIL );
   GtGetMouseXY( &x, &y );
   printf( "x=%d, y=%d\n", x, y );

   return 0;
}
