/*
 * $DOC$
 * $NAME$
 * GtSetInsert
 *
 * $ONELINER$
 * Change the Insert state
 *
 * $SYNTAX$
 * void GtSetInsert( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Reads or changes the Insert bit in the driver’s keyboard state. Check the resulting state with GtIsInsert().
 *
 * $SEEALSO$
 * GtIsInsert
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsInsert();

   GtSetInsert( T );
   printf( "Insert state: %s\n", GtIsInsert() ? "on" : "off" );
   GtSetInsert( previous );

   return 0;
}
