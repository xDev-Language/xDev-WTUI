/*
 * $DOC$
 * $NAME$
 * GtSetFontBold
 *
 * $ONELINER$
 * Change the text font weight
 *
 * $SYNTAX$
 * void GtSetFontBold( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls the active font weight. The setter also asks the driver to rebuild the font at the current cell height. Check the resulting state with GtIsFontBold().
 *
 * $SEEALSO$
 * GtIsFontBold
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsFontBold();

   GtSetFontBold( T );
   printf( "Font Bold state: %s\n", GtIsFontBold() ? "on" : "off" );
   GtSetFontBold( previous );

   return 0;
}
