/*
 * $DOC$
 * $NAME$
 * WCol
 *
 * $ONELINER$
 * Get the screen column of the left edge of the current window
 *
 * $SYNTAX$
 * int WCol( xBool centered );
 *
 * $ARGUMENTS$
 * `centered` - F gives the column where the window is. T gives the column where `WCenter( T )` would put it.
 *
 * $RETURNS$
 * The screen column of the left edge, zero-based. 0 for window 0.
 *
 * $DESCRIPTION$
 * The column belongs to the whole window, margins and frame included. It can be negative when the window lies partly left of the screen.
 *
 * $SEEALSO$
 * WRow, WLastRow, WLastCol, WFCol, WCenter
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 4, 12, 11, 52, T );
   WBox( NULL, 0 );
   DispOutF( NULL, "Left edge: column %d", WCol( F ) );
   SetPos( 1, 0 );
   DispOutF( NULL, "Centered it would be: %d", WCol( T ) );

   Inkey( 0, NIL );
   WClose();

   return 0;
}
