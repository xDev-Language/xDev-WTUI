/*
 * $DOC$
 * $NAME$
 * GtSetBordered
 *
 * $ONELINER$
 * Show or hide the window decorations
 *
 * $SYNTAX$
 * void GtSetBordered( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls the driver’s window frame and title bar. Check the resulting state with GtIsBordered().
 *
 * $SEEALSO$
 * GtIsBordered
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsBordered();

   GtSetBordered( F );
   printf( "Bordered state: %s\n", GtIsBordered() ? "on" : "off" );
   Inkey( 2, NIL );
   GtSetBordered( previous );

   return 0;
}
