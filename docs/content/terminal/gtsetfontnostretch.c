/*
 * $DOC$
 * $NAME$
 * GtSetFontNoStretch
 *
 * $ONELINER$
 * Control stretching narrow glyphs
 *
 * $SYNTAX$
 * void GtSetFontNoStretch( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls whether the driver preserves a narrow glyph’s width inside a cell. Check the resulting state with GtIsFontNoStretch().
 *
 * $SEEALSO$
 * GtIsFontNoStretch
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsFontNoStretch();

   GtSetFontNoStretch( T );
   printf( "Font No Stretch state: %s\n", GtIsFontNoStretch() ? "on" : "off" );
   GtSetFontNoStretch( previous );

   return 0;
}
