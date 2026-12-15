/*
 * $DOC$
 * $NAME$
 * GetDoSetKey
 *
 * $ONELINER$
 * Run a key callback in the context of a Get
 *
 * $SYNTAX$
 * xBool GetDoSetKey( SetKeyBlock block, Get *get, void *cargo );
 *
 * $ARGUMENTS$
 * `block` - the `SetKeyBlock` callback to run.
 * `get`   - the Get whose editing state is used by the callback.
 * `cargo` - the application data passed to `block`.
 *
 * $RETURNS$
 * T when the callback consumes the key, or F when it declines the key or `block` or `get` is NULL.
 *
 * $DESCRIPTION$
 * A changed editing buffer is assigned before the callback receives `ReadVar()` and `cargo`. The editing buffer is then refreshed from the variable. The READ’s updated flag is restored to the value it had immediately before the callback. A callback that ends the READ with `ReadKill()` sets the Get’s exit state to `GE_ESCAPE`.
 *
 * $SEEALSO$
 * SetKey, SetKeyGet, GetApplyKey, GuiApplyKey, ReadKill, ReadVar
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-classes.h"
#include "xdev-inkey.h"

static xBool HandleF2( const char *readVar, void *cargo )
{
   ( void )readVar;
   *( xBool * )cargo = T;

   return T;
}

int main( void )
{
   char  text[ 16 ] = "Sample";
   xBool called     = F;
   void *cargo      = NULL;
   Get  *get        = GetNewC( 3, 5, text, sizeof( text ), "sample", NULL );

   if( !get )
      return 1;

   SetKey( K_F2, HandleF2, &called );
   SetKeyBlock block   = SetKeyGet( K_F2, &cargo );
   xBool       handled = GetDoSetKey( block, get, cargo );

   SetKey( K_F2, NULL, NULL );
   GetFree( get );
   return handled && called ? 0 : 1;
}
