/*
 * $DOC$
 * $NAME$
 * ClEol
 *
 * $ONELINER$
 * Clear a row to its end with spaces in white on black
 *
 * $SYNTAX$
 * const char *ClEol( int row, int col );
 *
 * $ARGUMENTS$
 * `row` - Row to clear. `NIL` is the cursor row.
 * `col` - First column to clear. `NIL` is the cursor column.
 *
 * $RETURNS$
 * Always an empty string, as in xBase.
 *
 * $DESCRIPTION$
 * The short form of `ClearEol()`: the row is filled with spaces in color 7, W/N. The settings of `SetClearA()` and `SetClearB()` are not used. The cursor stays where it is.
 *
 * $SEEALSO$
 * ClearEol, ClWin, SetClearA, SetClearB
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DispOutAt( 3, 0, "Name: an old and much longer value", NULL );
   Inkey( 0, NIL );

   /* Remove the old value, then write the new one */
   ClEol( 3, 6 );
   DispOutAt( 3, 6, "new", NULL );
   Inkey( 0, NIL );

   return 0;
}
