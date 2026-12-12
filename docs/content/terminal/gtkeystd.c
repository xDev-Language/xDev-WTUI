/*
 * $DOC$
 * $NAME$
 * GtKeyStd
 *
 * $ONELINER$
 * Convert an extended key to its key code
 *
 * $SYNTAX$
 * int GtKeyStd( int key );
 *
 * $ARGUMENTS$
 * `key` - is a value returned by `Inkey()`, an extended key or a key code.
 *
 * $RETURNS$
 * The key code `K_...` of the key. A value that is not an extended key comes back unchanged.
 *
 * $DESCRIPTION$
 * `Inkey()` with `INKEY_EXT` in its mask gives every key and event as an extended key, which keeps the key and the keys held with it apart. `GtKeyStd()` gives the key code that `Inkey()` would return without `INKEY_EXT`, so one loop can read extended keys and still compare with the `K_...` constants of `xdev-inkey.h`.
 *
 * A key code joins the key and the keys held with it and so has one number for Ctrl+C and PgDn, or for Ctrl+S and the Left arrow. Use `GtKeyVal()` and `GtKeyMod()` to tell such keys apart.
 *
 * A move of the mouse gives `K_MOUSEMOVE`, a button of the mouse and an event give their own code, for example `K_LBUTTONDOWN` or `K_RESIZE`. A character outside ASCII has no key code and comes back unchanged. `GtKeyChar()` gives its text.
 *
 * $SEEALSO$
 * GtKeyMod, GtKeyVal, GtKeyChar, Inkey, LastKey
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-inkey.h"

int main( void )
{
   int key = 0;

   DispOutAt( 0, 2, "Press keys. Esc ends.", NULL );
   while( GtKeyStd( key ) != K_ESC )
   {
      key = Inkey( 0, INKEY_KEYBOARD | INKEY_EXT );
      SetPos( 2, 2 );
      DispOutF( NULL, "Key code %5d   key %5d   held with %2d", GtKeyStd( key ), GtKeyVal( key ), GtKeyMod( key ) );
   }

   return 0;
}
