/*
 * $DOC$
 * $NAME$
 * MShow
 *
 * $ONELINER$
 * Display the mouse pointer
 *
 * $SYNTAX$
 * void MShow( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Display the mouse pointer hidden by `MHide()`, as `MSetCursor( T )` does. The visible effect depends on the active driver.
 *
 * $SEEALSO$
 * MHide, MSetCursor
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   MHide();
   DispOutAt( 2, 4, "Press a key to show the mouse pointer.", NULL );
   Inkey( 0, NIL );
   MShow();
   Inkey( 0, NIL );

   return 0;
}
