/*
 * $DOC$
 * $NAME$
 * WFRow
 *
 * $ONELINER$
 * Get the top row of the formatted area of the current window
 *
 * $SYNTAX$
 * int WFRow( xBool relative );
 *
 * $ARGUMENTS$
 * `relative` - F gives the screen row of the top of the formatted area. T gives the top margin in rows.
 *
 * $RETURNS$
 * The row or the margin, as `relative` asks. For window 0 the top row of the area of `WBoard()`.
 *
 * $DESCRIPTION$
 * `WFRow()`, `WFCol()`, `WFLastRow()` and `WFLastCol()` describe the formatted area: the part of the window inside the margins set by `WFormat()` and `WBox()`, where output goes. Row 0 of the output is the screen row `WFRow( F )`.
 *
 * $SEEALSO$
 * WFCol, WFLastRow, WFLastCol, WFormat, WRow
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 4, 12, 11, 52, T );
   WBox( NULL, 0 );
   DispOutF( NULL, "Window row %d, output starts at row %d", WRow( F ), WFRow( F ) );
   SetPos( 1, 0 );
   DispOutF( NULL, "Top margin: %d", WFRow( T ) );

   Inkey( 0, NIL );
   WClose();

   return 0;
}
