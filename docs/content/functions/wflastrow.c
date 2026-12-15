/*
 * $DOC$
 * $NAME$
 * WFLastRow
 *
 * $ONELINER$
 * Get the bottom row of the formatted area of the current window
 *
 * $SYNTAX$
 * int WFLastRow( xBool relative );
 *
 * $ARGUMENTS$
 * `relative` - F gives the screen row of the bottom of the formatted area. T gives the bottom margin in rows.
 *
 * $RETURNS$
 * The row or the margin, as `relative` asks. For window 0 the bottom row of the area of `WBoard()`, or with T the rows left free under it.
 *
 * $DESCRIPTION$
 * `WFLastRow( F ) - WFRow( F ) + 1` is the number of rows that output can use in the current window.
 *
 * $SEEALSO$
 * WFRow, WFCol, WFLastCol, WFormat, WLastRow
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 4, 12, 11, 52, T );
   WBox( NULL, 0 );
   DispOutF( NULL, "Rows for output: %d", WFLastRow( F ) - WFRow( F ) + 1 );

   Inkey( 0, NIL );
   WClose();

   return 0;
}
