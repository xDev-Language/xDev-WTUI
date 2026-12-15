/*
 * $DOC$
 * $NAME$
 * GtSetFontSmooth
 *
 * $ONELINER$
 * Change the font smoothing setting
 *
 * $SYNTAX$
 * void GtSetFontSmooth( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls the font quality flag. The setter also asks the driver to rebuild the font at the current cell height. Check the resulting state with GtIsFontSmooth().
 *
 * $SEEALSO$
 * GtIsFontSmooth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsFontSmooth();

   GtSetFontSmooth( T );
   printf( "Font Smooth state: %s\n", GtIsFontSmooth() ? "on" : "off" );
   GtSetFontSmooth( previous );

   return 0;
}
