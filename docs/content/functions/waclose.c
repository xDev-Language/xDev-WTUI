/*
 * $DOC$
 * $NAME$
 * WAClose
 *
 * $ONELINER$
 * Close all windows
 *
 * $SYNTAX$
 * int WAClose( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * 0, or -1 when no window is open.
 *
 * $DESCRIPTION$
 * Close every open window at once. The screen, window 0, is current again and shows what the windows covered.
 *
 * $SEEALSO$
 * WClose, WOpen, WNum
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   for( int i = 0; i < 4; ++i )
   {
      WOpen( 2 + i * 2, 5 + i * 8, 8 + i * 2, 35 + i * 8, T );
      WBox( NULL, 0 );
      DispOutF( NULL, "Window %d", WSelect( NIL ) );
   }

   Inkey( 0, NIL );
   WAClose();
   Inkey( 0, NIL );

   return 0;
}
