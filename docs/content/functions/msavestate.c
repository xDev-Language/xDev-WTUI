/*
 * $DOC$
 * $NAME$
 * MSaveState
 *
 * $ONELINER$
 * Save the current state of the mouse
 *
 * $SYNTAX$
 * void MSaveState( MouseSaveState *state );
 *
 * $ARGUMENTS$
 * `state` - `MouseSaveState` structure that receives the state of the mouse.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Save the position of the mouse pointer, its visibility and the region set by `MSetBounds()`. Pass the structure to `MRestState()` to bring the state back. The structure needs no release.
 *
 * The fields are `row` and `col` for the position, `visible`, and `region` (a `MouseRegion`). A `NIL` bottom or right of the region stands for the edge of the screen, so a region that reached the edge still follows the size of the screen after `MRestState()`.
 *
 * $SEEALSO$
 * MRestState, MSetBounds, MSetCursor
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   MouseSaveState saved;

   MSaveState( &saved );
   MSetBounds( 5, 10, 15, 60 );
   MSetCursor( F );
   DispOutAt( 2, 4, "Press a key to restore the mouse.", NULL );
   Inkey( 0, NIL );
   MRestState( &saved );

   return 0;
}
