/*
 * $DOC$
 * $NAME$
 * SetKeyGet
 *
 * $ONELINER$
 * Inspect the callback and application data registered for a key
 *
 * $SYNTAX$
 * SetKeyBlock SetKeyGet( int key, void **cargo );
 *
 * $ARGUMENTS$
 * `key`   - Key code to look up.
 * `cargo` - Optional output pointer for the registered application data. Pass `NULL` to retrieve only the callback.
 *
 * $RETURNS$
 * The registered callback, or `NULL` if the key has no binding. An unbound key also writes `NULL` to `*cargo` when provided.
 *
 * $DESCRIPTION$
 * Use this function when you need to inspect a binding or save it for later restoration. Setting and removing bindings is done with `SetKey()`.
 *
 * $SEEALSO$
 * SetKey, Inkey, LastKey
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-wtui-inkey.h"

#include <stdio.h>

static xBool OnF2( const char *readVar, void *cargo )
{
   ( void )readVar;
   ( void )cargo;

   return T;
}

int main( void )
{
   int state = 0;
   void *cargo = NULL;

   SetKey( K_F2, OnF2, &state );

   SetKeyBlock block = SetKeyGet( K_F2, &cargo );
   puts( block == OnF2 && cargo == &state ? "Binding confirmed" : "Binding missing" );

   SetKey( K_F2, NULL, NULL );
   return 0;
}
