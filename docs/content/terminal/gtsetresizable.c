/*
 * $DOC$
 * $NAME$
 * GtSetResizable
 *
 * $ONELINER$
 * Enable or disable interactive resizing
 *
 * $SYNTAX$
 * void GtSetResizable( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls interactive resizing through the window manager. Check the resulting state with GtIsResizable().
 *
 * $SEEALSO$
 * GtIsResizable
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsResizable();

   GtSetResizable( F );
   printf( "Resizable state: %s\n", GtIsResizable() ? "on" : "off" );
   GtSetResizable( previous );

   return 0;
}
