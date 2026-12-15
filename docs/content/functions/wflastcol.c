/*
 * $DOC$
 * $NAME$
 * WFLastCol
 *
 * $ONELINER$
 * Get the right column of the formatted area of the current window
 *
 * $SYNTAX$
 * int WFLastCol( xBool relative );
 *
 * $ARGUMENTS$
 * `relative` - F gives the screen column of the right side of the formatted area. T gives the right margin in columns.
 *
 * $RETURNS$
 * The column or the margin, as `relative` asks. For window 0 the right column of the area of `WBoard()`, or with T the columns left free at its right.
 *
 * $DESCRIPTION$
 * `WFLastCol( F ) - WFCol( F ) + 1` is the number of columns that output can use in the current window.
 *
 * $SEEALSO$
 * WFRow, WFCol, WFLastRow, WFormat, WLastCol
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 4, 12, 11, 52, T );
   WBox( NULL, 0 );
   DispOutF( NULL, "Columns for output: %d", WFLastCol( F ) - WFCol( F ) + 1 );

   Inkey( 0, NIL );
   WClose();

   return 0;
}
