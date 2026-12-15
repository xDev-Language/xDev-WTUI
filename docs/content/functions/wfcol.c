/*
 * $DOC$
 * $NAME$
 * WFCol
 *
 * $ONELINER$
 * Get the left column of the formatted area of the current window
 *
 * $SYNTAX$
 * int WFCol( xBool relative );
 *
 * $ARGUMENTS$
 * `relative` - F gives the screen column of the left side of the formatted area. T gives the left margin in columns.
 *
 * $RETURNS$
 * The column or the margin, as `relative` asks. For window 0 the left column of the area of `WBoard()`.
 *
 * $DESCRIPTION$
 * Column 0 of the output in the current window is the screen column `WFCol( F )`. After `WBox()` the left margin is 1, the width of the frame.
 *
 * $SEEALSO$
 * WFRow, WFLastRow, WFLastCol, WFormat, WCol
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 4, 12, 11, 52, T );
   WBox( NULL, 0 );
   DispOutF( NULL, "Window column %d, output starts at column %d", WCol( F ), WFCol( F ) );

   Inkey( 0, NIL );
   WClose();

   return 0;
}
