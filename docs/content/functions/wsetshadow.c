/*
 * $DOC$
 * $NAME$
 * WSetShadow
 *
 * $ONELINER$
 * Set the shadow color of new windows
 *
 * $SYNTAX$
 * int WSetShadow( int color );
 *
 * $ARGUMENTS$
 * `color` - Color number of the shadow, 0 to 255, for example `ColorToN( "N+/N" )`. -1 opens windows without a shadow. `NIL` or any other number keeps the setting.
 *
 * $RETURNS$
 * The shadow color before the call, -1 when there was none.
 *
 * $DESCRIPTION$
 * The windows opened after the call get a shadow one row high under the window and two columns wide at its right. The shadow shows the screen under it in the given color. Windows that are already open do not change. At the start windows have no shadow.
 *
 * A window with a shadow is always cleared when it opens, also with `clear` F in `WOpen()`.
 *
 * $SEEALSO$
 * WOpen, ColorToN
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   int before = WSetShadow( ColorToN( "N+/N" ) );

   WOpen( 4, 10, 11, 50, T );
   WBox( NULL, 0 );
   DispOutAt( 0, 0, "A window with a shadow", NULL );
   Inkey( 0, NIL );

   WClose();
   WSetShadow( before );

   return 0;
}
