/*
 * $DOC$
 * $NAME$
 * GtKeyVal
 *
 * $ONELINER$
 * Get the key of an extended key alone, without the keys held with it
 *
 * $SYNTAX$
 * int GtKeyVal( int key );
 *
 * $ARGUMENTS$
 * `key` - is an extended key, a value returned by `Inkey()` with `INKEY_EXT` in its mask.
 *
 * $RETURNS$
 * A constant `KX_...` for a key that is not a character, otherwise the Unicode code of the character. The key code `K_...` for the mouse and for an event. A value that is not an extended key comes back unchanged.
 *
 * $DESCRIPTION$
 * The result does not change with Shift, Ctrl or Alt: the Left arrow is `KX_LEFT` whether it was pressed alone, with Shift or with Ctrl. `GtKeyMod()` gives the keys held with it.
 *
 * The constants of `xdev-inkey.h` are `KX_F1` to `KX_F12` (1 to 12), `KX_UP`, `KX_DOWN`, `KX_LEFT`, `KX_RIGHT`, `KX_HOME`, `KX_END`, `KX_PGUP`, `KX_PGDN`, `KX_INS`, `KX_DEL`, `KX_BS`, `KX_TAB`, `KX_ESC`, `KX_ENTER`, `KX_CENTER` (5 of the keypad), `KX_PRTSCR` and `KX_PAUSE` (13 to 29). They are not the key codes `K_...`: do not mix the two sets.
 *
 * A letter may come in either case, also when it is held with Ctrl or Alt, so compare it with both.
 *
 * Extended keys come from the drivers with their own window. The terminal driver gives an extended key only for Ctrl with a letter. Its other keys are key codes, which come back unchanged: `K_LEFT` there, not `KX_LEFT`.
 *
 * $SEEALSO$
 * GtKeyMod, GtKeyStd, GtKeyChar, Inkey
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-inkey.h"

int main( void )
{
   int key;

   DispOutAt( 0, 2, "Press the Left arrow, alone or with Shift.", NULL );
   key = Inkey( 0, INKEY_KEYBOARD | INKEY_EXT );

   if( GtKeyVal( key ) == KX_LEFT )
      DispOutAt( 2, 2, IIF( GtKeyMod( key ) & KF_SHIFT, "Shift+Left: mark", "Left: move" ), NULL );

   Inkey( 0, NIL );
   return 0;
}
