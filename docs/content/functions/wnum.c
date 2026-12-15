/*
 * $DOC$
 * $NAME$
 * WNum
 *
 * $ONELINER$
 * Get the highest number of an open window
 *
 * $SYNTAX$
 * int WNum( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The highest number among the open windows, 0 when no window is open.
 *
 * $DESCRIPTION$
 * Tell whether any window is open and how far their numbers go. It is not the count of windows: after a window in the middle is closed its number is free, and `WOpen()` gives it to the next window.
 *
 * $SEEALSO$
 * WOpen, WSelect, WAClose
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   WOpen( 2, 2, 8, 30, T );
   WOpen( 4, 10, 10, 40, T );
   WBox( NULL, 0 );
   DispOutF( NULL, "Highest window: %d", WNum() );

   Inkey( 0, NIL );
   WAClose();

   return 0;
}
