/*
 * $DOC$
 * $NAME$
 * GtSetFontClearBackground
 *
 * $ONELINER$
 * Control clearing the text cell background
 *
 * $SYNTAX$
 * void GtSetFontClearBackground( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls whether each cell background is cleared before the glyph is drawn. Check the resulting state with GtIsFontClearBackground().
 *
 * $SEEALSO$
 * GtIsFontClearBackground
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsFontClearBackground();

   GtSetFontClearBackground( T );
   printf( "Font Clear Background state: %s\n", GtIsFontClearBackground() ? "on" : "off" );
   GtSetFontClearBackground( previous );

   return 0;
}
