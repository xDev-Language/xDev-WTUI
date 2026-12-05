/*
 * $DOC$
 * $NAME$
 * MHide
 *
 * $ONELINER$
 * Hide the mouse pointer
 *
 * $SYNTAX$
 * void MHide( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Hide the mouse pointer over the window, as `MSetCursor( F )` does. Use `MShow()` to display it again. The visible effect depends on the active driver.
 *
 * $SEEALSO$
 * MShow, MSetCursor
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   MHide();
   DispOutAt( 2, 4, "The mouse pointer is hidden. Press a key.", NULL );
   Inkey( 0, NIL );
   MShow();

   return 0;
}
