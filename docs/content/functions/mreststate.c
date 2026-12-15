/*
 * $DOC$
 * $NAME$
 * MRestState
 *
 * $ONELINER$
 * Re-establish a saved state of the mouse
 *
 * $SYNTAX$
 * void MRestState( const MouseSaveState *state );
 *
 * $ARGUMENTS$
 * `state` - `MouseSaveState` structure filled by `MSaveState()`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Bring back a state saved by `MSaveState()`: first the region of `MSetBounds()`, then the visibility of the pointer, then its position. The position is held in the restored region. With a driver that owns a window, the real pointer moves to the restored position, as with `MSetPos()`.
 *
 * $SEEALSO$
 * MSaveState, MSetBounds, MSetCursor, MSetPos
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   MouseSaveState saved;

   MSaveState( &saved );
   MSetBounds( 0, 0, 2, MaxCol() );
   DispOutAt( 1, 4, "The mouse is held in the top three rows. Press a key.", NULL );
   Inkey( 0, NIL );
   MRestState( &saved );

   return 0;
}
