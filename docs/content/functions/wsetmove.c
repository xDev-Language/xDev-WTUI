/*
 * $DOC$
 * $NAME$
 * WSetMove
 *
 * $ONELINER$
 * Turn moving of windows with the arrow keys on or off
 *
 * $SYNTAX$
 * xBool WSetMove( int on );
 *
 * $ARGUMENTS$
 * `on` - T turns moving on, F turns it off, `NIL` reads the setting without changing it.
 *
 * $RETURNS$
 * The setting before the call, T or F.
 *
 * $DESCRIPTION$
 * While moving is on and Scroll Lock is lit, the arrow keys move the current window instead of reaching the program. The step comes from `WStep()`, the limits from `WBoard()` and `WMode()`. Moving is on at the start. Turn it off in a program that reads the arrow keys itself and must get them also with Scroll Lock on.
 *
 * $SEEALSO$
 * WStep, WMove, WMode
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   xBool before = WSetMove( F );

   WOpen( 5, 10, 12, 50, T );
   WBox( NULL, 0 );
   DispOutAt( 0, 0, "This window stays in place", NULL );
   Inkey( 0, NIL );

   WClose();
   WSetMove( before );

   return 0;
}
