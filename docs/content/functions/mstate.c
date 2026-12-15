/*
 * $DOC$
 * $NAME$
 * MState
 *
 * $ONELINER$
 * Return the current state of the mouse
 *
 * $SYNTAX$
 * xBool MState( MouseState *state );
 *
 * $ARGUMENTS$
 * `state` - `MouseState` structure that receives the state of the mouse. It must not be `NULL`.
 *
 * $RETURNS$
 * `T` when there is a mouse. `F` when there is none; all fields of `state` are 0 then.
 *
 * $DESCRIPTION$
 * One call gives everything about the mouse: the position, the buttons, the visibility of the pointer and the number of presses. Pending events are read first, so the state is current.
 *
 * The fields are `x` and `y` for the position in pixels, `row` and `col` for the position in rows and columns, `left` and `right` for the buttons (`LLM_BUTTON_DOWN` or `LLM_BUTTON_UP`), `visible` (`T` when the pointer is shown), `driver`, `shape`, `clicksLeft` and `clicksRight`.
 *
 * `clicksLeft` and `clicksRight` are the presses of the left and the right button since the last `MState()` call. Each call starts counting them anew, so call `MState()` once to throw old presses away.
 *
 * The position in pixels is the top left corner of the cell. A cell is `GtGetFontWidth()` pixels wide and `GtGetFontSize()` pixels high, 8 by 16 in a terminal.
 *
 * `driver` is always 0, because there is no mouse driver with a version, and `shape` is always `LLM_CURSOR_ARROW`. Test the result of the function, not `driver`, to learn whether a mouse is there.
 *
 * The constants `LLM_...` are in `xdev-llibg.h`.
 *
 * $SEEALSO$
 * MPresent, MRow, MCol, MLeftDown, MRightDown, MSetClip, MSaveState
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-inkey.h"
#include "xdev-llibg.h"

int main( void )
{
   MouseState state;

   MShow();
   DispOutAt( 0, 4, "Move the mouse and press its buttons. Esc ends.", NULL );

   while( Inkey( 0.1, NIL ) != K_ESC && MState( &state ) )
   {
      SetPos( 2, 4 );
      DispOutF( NULL, "Row %3d  Col %3d  Left %-4s  Right %-4s", state.row, state.col, IIF( state.left == LLM_BUTTON_DOWN, "down", "up" ),
                IIF( state.right == LLM_BUTTON_DOWN, "down", "up" ) );
   }

   MHide();
   return 0;
}
