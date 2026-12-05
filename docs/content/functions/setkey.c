/*
 * $DOC$
 * $NAME$
 * SetKey
 *
 * $ONELINER$
 * Bind a callback to a key during a wait state
 *
 * $SYNTAX$
 * SetKeyBlock SetKey( int key, SetKeyBlock block, void *cargo );
 *
 * $ARGUMENTS$
 * `key`   - Key code, such as `K_F2` from xdev-wtui-inkey.h.
 * `block` - `SetKeyBlock` callback to run for the key. Pass `NULL` to remove its binding.
 * `cargo` - Application data passed to the callback.
 *
 * $RETURNS$
 * The previous callback for the key, or `NULL` if none was registered.
 *
 * $DESCRIPTION$
 * The callback can intercept a key during a READ, `AChoice()`, `MemoEdit()`, or `MenuTo()`. Return `T` to consume the key or `F` to let the current wait state handle it. Direct calls to `Inkey()` return events without invoking these callbacks.
 *
 * Use `SetKeyGet()` to inspect the registered callback and its data before changing a binding.
 *
 * $SEEALSO$
 * SetKeyGet, LastKey, Inkey, AChoice, MenuTo, MemoEdit
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-wtui-inkey.h"

static xBool OnF2( const char *readVar, void *cargo )
{
   ( void )readVar;
   DispOutAt( 7, 4, cargo, NULL );

   return T;
}

int main( void )
{
   const char *items[] = { "Press F2 for help", "Quit", NULL };

   SetKey( K_F2, OnF2, "Use Enter to select or Esc to close." );
   AChoice( 2, 4, 5, 28, items, NIL, NULL, NULL, NIL, NIL, NULL );
   SetKey( K_F2, NULL, NULL );

   return 0;
}
