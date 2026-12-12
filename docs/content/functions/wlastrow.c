/*
 * $DOC$
 * $NAME$
 * WLastRow
 *
 * $ONELINER$
 * Get the screen row of the bottom edge of the current window
 *
 * $SYNTAX$
 * int WLastRow( xBool centered );
 *
 * $ARGUMENTS$
 * `centered` - F gives the row where the window is. T gives the row where `WCenter( T )` would put it.
 *
 * $RETURNS$
 * The screen row of the bottom edge, zero-based. `MaxRow()` of the screen for window 0.
 *
 * $DESCRIPTION$
 * The row belongs to the whole window, margins and frame included. `WLastRow( F ) - WRow( F ) + 1` is the height of the window.
 *
 * $SEEALSO$
 * WRow, WCol, WLastCol, WFLastRow
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 4, 12, 11, 52, T );
   WBox( NULL, 0 );
   DispOutF( NULL, "Height: %d rows", WLastRow( F ) - WRow( F ) + 1 );

   Inkey( 0, NIL );
   WClose();

   return 0;
}
