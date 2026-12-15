/*
 * $DOC$
 * $NAME$
 * WSelect
 *
 * $ONELINER$
 * Make a window current or get the current window
 *
 * $SYNTAX$
 * int WSelect( int window );
 *
 * $ARGUMENTS$
 * `window` - Number of an open window, 0 for the screen. `NIL` only reads the current window.
 *
 * $RETURNS$
 * The number of the current window. -1 when `window` is not open.
 *
 * $DESCRIPTION$
 * Make an open window the current one and put it on top of the others. Output and the cursor then belong to that window. Window 0, the screen, can be made current as well, but it always stays under all windows.
 *
 * $SEEALSO$
 * WOpen, WClose, WNum
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   int first = WOpen( 2, 2, 9, 35, T );
   WBox( NULL, 0 );
   DispOutAt( 0, 0, "First", NULL );

   WOpen( 5, 20, 12, 55, T );
   WBox( NULL, 0 );
   DispOutAt( 0, 0, "Second", NULL );
   Inkey( 0, NIL );

   WSelect( first );
   DispOutAt( 1, 0, "On top again", NULL );
   Inkey( 0, NIL );
   WAClose();

   return 0;
}
