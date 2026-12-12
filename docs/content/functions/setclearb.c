/*
 * $DOC$
 * $NAME$
 * SetClearB
 *
 * $ONELINER$
 * Set the character used for clearing
 *
 * $SYNTAX$
 * const char *SetClearB( int character );
 *
 * $ARGUMENTS$
 * `character` - Unicode code point, 0 to 0xFFFF, for example 0x2591 for a light shade. `NIL` sets a space, the character at the start. Any other number keeps the setting.
 *
 * $RETURNS$
 * Always an empty string, as in xBase.
 *
 * $DESCRIPTION$
 * Set the character that fills a cleared area: in `ClearWin()`, `ClearEol()` and `ClearSlow()` when they get no character of their own, in `WOpen()` when it clears the new window, and in `WBox()` with the frame types that fill the window. `ClWin()` and `ClEol()` do not use it. Read the setting with `GetClearB()`.
 *
 * $SEEALSO$
 * GetClearB, SetClearA, ClearWin, WOpen, WBox
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   int before = GetClearB();

   /* The desktop under the windows: a light shade */
   SetClearB( 0x2591 );
   ClearWin( 0, 0, NIL, NIL, ColorToN( "W/B" ), NIL );

   /* The windows themselves are cleared with spaces */
   SetClearB( ' ' );
   WOpen( 5, 10, 12, 50, T );
   WBox( NULL, 0 );
   DispOutAt( 0, 0, "A window on a shaded desktop", NULL );
   Inkey( 0, NIL );

   WClose();
   SetClearB( before );

   return 0;
}
