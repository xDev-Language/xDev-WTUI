/*
 * $DOC$
 * $NAME$
 * GtKeyMod
 *
 * $ONELINER$
 * Get the keys held with an extended key: Shift, Ctrl, Alt
 *
 * $SYNTAX$
 * int GtKeyMod( int key );
 *
 * $ARGUMENTS$
 * `key` - is an extended key, a value returned by `Inkey()` with `INKEY_EXT` in its mask.
 *
 * $RETURNS$
 * The flags `KF_...` of the keys held with the key, joined by bitwise OR. 0 when no key was held, for a key code that is not an extended key and for a move of the mouse.
 *
 * $DESCRIPTION$
 * The flags are `KF_SHIFT` (1), `KF_CTRL` (2), `KF_ALT` (4) and `KF_KEYPAD` (8), which tells that the key is on the numeric keypad. They are in `xdev-inkey.h`. Test a flag with `&`.
 *
 * Buttons and the wheel of the mouse carry the flags too, so a click with Shift can be told from a plain click.
 *
 * Use it where a key code `K_...` is not enough: Ctrl+C and PgDn share the key code 3, and Shift with an arrow has the key code of the arrow alone.
 *
 * Extended keys come from the drivers with their own window. The terminal driver gives an extended key only for Ctrl with a letter. Its other keys are key codes, so the result is 0 for them.
 *
 * $SEEALSO$
 * GtKeyVal, GtKeyStd, GtIsShift, GtIsCtrl, GtIsAlt, Inkey
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-inkey.h"

int main( void )
{
   int key;

   DispOutAt( 0, 2, "Press PgDn or Ctrl+C.", NULL );
   key = Inkey( 0, INKEY_KEYBOARD | INKEY_EXT );

   // K_PGDN and K_CTRL_C are the same key code
   if( GtKeyStd( key ) == K_PGDN )
      DispOutAt( 2, 2, IIF( GtKeyMod( key ) & KF_CTRL, "Ctrl+C", "PgDn" ), NULL );

   Inkey( 0, NIL );
   return 0;
}
