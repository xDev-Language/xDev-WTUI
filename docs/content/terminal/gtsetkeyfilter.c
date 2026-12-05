/*
 * $DOC$
 * $NAME$
 * GtSetKeyFilter
 *
 * $ONELINER$
 * Install a callback that filters input key codes
 *
 * $SYNTAX$
 * void GtSetKeyFilter( ItemBlock block );
 *
 * $ARGUMENTS$
 * `block` - is called with the queued key code. Return a replacement code or 0 to discard the key. Pass `NULL` to remove the callback.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * The filter runs when a key is consumed from the input buffer. It can normalize selected input before the application receives it.
 *
 * $SEEALSO$
 * GtSetKeyRead, Inkey
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

static int normalize( int key )
{
   return key == 'a' ? 'A' : key;
}

int main( void )
{
   puts( "Press a key. Lowercase a is converted to uppercase A." );
   GtSetKeyFilter( normalize );
   int key = Inkey( 5, NIL );
   GtSetKeyFilter( NULL );
   printf( "Key code: %d\n", key );

   return 0;
}
