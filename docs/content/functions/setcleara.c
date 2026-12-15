/*
 * $DOC$
 * $NAME$
 * SetClearA
 *
 * $ONELINER$
 * Set the color used for clearing
 *
 * $SYNTAX$
 * const char *SetClearA( int color );
 *
 * $ARGUMENTS$
 * `color` - Color number, 0 to 255, for example `ColorToN( "W/B" )`. `NIL` sets 7, W/N, the color at the start. Any other number keeps the setting.
 *
 * $RETURNS$
 * Always an empty string, as in xBase.
 *
 * $DESCRIPTION$
 * Set the color that `ClearWin()` and `ClearEol()` use when they get no color of their own, and that `ClearSlow()` always uses. `ClWin()` and `ClEol()` do not use it. Read the setting with `GetClearA()`.
 *
 * $SEEALSO$
 * GetClearA, SetClearB, ClearWin, ClearEol, ClearSlow, ColorToN
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   int before = GetClearA();

   SetClearA( ColorToN( "W/B" ) );
   ClearWin( 0, 0, NIL, NIL, NIL, NIL );
   DispOutAt( 2, 2, "Cleared in white on blue", "W+/B" );
   Inkey( 0, NIL );

   SetClearA( before );

   return 0;
}
