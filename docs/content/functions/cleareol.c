/*
 * $DOC$
 * $NAME$
 * ClearEol
 *
 * $ONELINER$
 * Clear a row to its end with a color and a character
 *
 * $SYNTAX$
 * const char *ClearEol( int row, int col, int color, int character );
 *
 * $ARGUMENTS$
 * `row`       - Row to clear. `NIL` is the cursor row.
 * `col`       - First column to clear. `NIL` is the cursor column.
 * `color`     - Color number, 0 to 255, for example `ColorToN( "N/W" )`. `NIL` is the color of `SetClearA()`.
 * `character` - Unicode code point of the fill character. `NIL` is the character of `SetClearB()`.
 *
 * $RETURNS$
 * Always an empty string, as in xBase.
 *
 * $DESCRIPTION$
 * Fill one row from the given column to the last column. The cursor stays where it is, so text can follow at once.
 *
 * $SEEALSO$
 * ClEol, ClearWin, SetClearA, SetClearB
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   /* A status row: clear it in black on white, then write over it */
   ClearEol( MaxRow(), 0, ColorToN( "N/W" ), ' ' );
   DispOutAt( MaxRow(), 1, "Ready", "N/W" );

   Inkey( 0, NIL );

   return 0;
}
