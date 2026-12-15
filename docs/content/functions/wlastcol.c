/*
 * $DOC$
 * $NAME$
 * WLastCol
 *
 * $ONELINER$
 * Get the screen column of the right edge of the current window
 *
 * $SYNTAX$
 * int WLastCol( xBool centered );
 *
 * $ARGUMENTS$
 * `centered` - F gives the column where the window is. T gives the column where `WCenter( T )` would put it.
 *
 * $RETURNS$
 * The screen column of the right edge, zero-based. `MaxCol()` of the screen for window 0.
 *
 * $DESCRIPTION$
 * The column belongs to the whole window, margins and frame included. `WLastCol( F ) - WCol( F ) + 1` is the width of the window.
 *
 * $SEEALSO$
 * WRow, WCol, WLastRow, WFLastCol
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 4, 12, 11, 52, T );
   WBox( NULL, 0 );
   DispOutF( NULL, "Width: %d columns", WLastCol( F ) - WCol( F ) + 1 );

   Inkey( 0, NIL );
   WClose();

   return 0;
}
