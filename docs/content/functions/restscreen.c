/*
 * $DOC$
 * $NAME$
 * RestScreen
 *
 * $ONELINER$
 * Display a saved screen region to a specified location
 *
 * $SYNTAX$
 * void RestScreen( int top, int left, int bottom, int right, const char *screen );
 *
 * $ARGUMENTS$
 * `top`    - Inclusive, zero-based top row. `NIL` uses the top screen boundary.
 * `left`   - Inclusive, zero-based left column. `NIL` uses the left screen boundary.
 * `bottom` - Inclusive, zero-based bottom row. `NIL` uses the bottom screen boundary.
 * `right`  - Inclusive, zero-based right column. `NIL` uses the right screen boundary.
 * `screen` - Buffer returned by SaveScreen(), or NULL for no restore.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Draw the saved cells at the given screen location. You can restore them to the original location or move them to another rectangle with the same dimensions as the saved region. The cells are drawn row by row in the order they were saved. If the rectangle holds more cells than the buffer, for example because the screen grew since `SaveScreen()`, the restore stops after the last saved cell and leaves the rest of the rectangle unchanged.
 *
 * The caller keeps ownership of the buffer and can restore it more than once. Release it with `free()` after the last restore. A `NULL` buffer leaves the screen unchanged.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-box.h"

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
