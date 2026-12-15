/*
 * $DOC$
 * $NAME$
 * WRow
 *
 * $ONELINER$
 * Get the screen row of the top edge of the current window
 *
 * $SYNTAX$
 * int WRow( xBool centered );
 *
 * $ARGUMENTS$
 * `centered` - F gives the row where the window is. T gives the row where `WCenter( T )` would put it.
 *
 * $RETURNS$
 * The screen row of the top edge, zero-based. 0 for window 0.
 *
 * $DESCRIPTION$
 * `WRow()`, `WCol()`, `WLastRow()` and `WLastCol()` give the four edges of the whole current window on the screen, margins and frame included. The row can be negative or below the screen when the window lies partly outside.
 *
 * $SEEALSO$
 * WCol, WLastRow, WLastCol, WFRow, WCenter
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 4, 12, 11, 52, T );
   WBox( NULL, 0 );
   DispOutF( NULL, "Window at %d, %d - %d, %d", WRow( F ), WCol( F ), WLastRow( F ), WLastCol( F ) );

   Inkey( 0, NIL );
   WClose();

   return 0;
}
