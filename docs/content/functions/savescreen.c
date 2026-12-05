/*
 * $DOC$
 * $NAME$
 * SaveScreen
 *
 * $ONELINER$
 * Save a screen region for later display
 *
 * $SYNTAX$
 * char *SaveScreen( int top, int left, int bottom, int right );
 *
 * $ARGUMENTS$
 * `top`    - Inclusive, zero-based top row. `NIL` uses the top screen boundary.
 * `left`   - Inclusive, zero-based left column. `NIL` uses the left screen boundary.
 * `bottom` - Inclusive, zero-based bottom row. `NIL` uses the bottom screen boundary.
 * `right`  - Inclusive, zero-based right column. `NIL` uses the right screen boundary.
 *
 * $RETURNS$
 * An allocated buffer containing the saved cells. Release it with free().
 *
 * $DESCRIPTION$
 * Capture the characters and attributes of an inclusive rectangle before drawing a temporary control. An edge set to `NIL` uses the corresponding edge of the current text window. `RestScreen()` can later draw the saved cells at the original location or a different location with the same dimensions.
 *
 * The returned buffer contains binary screen data. Keep it until the last restore and then release it with `free()`.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-wtui-box.h"

#include <stdlib.h>

int main( void )
{
   SetPos( 2, 2 );
   DispOut( "Original screen", NULL );
   char *screen = SaveScreen( 1, 1, 5, 30 );

   DispBox( 1, 1, 5, 30, B_DOUBLE, "BG+/B" );
   SetPos( 2, 2 );
   DispOut( "Press a key to restore", NULL );
   Inkey( 0, NIL );

   RestScreen( 1, 1, 5, 30, screen );
   free( screen );

   Inkey( 0, NIL );

   return 0;
}
