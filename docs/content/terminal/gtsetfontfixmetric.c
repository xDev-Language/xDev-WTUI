/*
 * $DOC$
 * $NAME$
 * GtSetFontFixMetric
 *
 * $ONELINER$
 * Control fixed-width glyph drawing
 *
 * $SYNTAX$
 * void GtSetFontFixMetric( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls the fixed-width drawing metric used for each character in a text cell. Check the resulting state with GtIsFontFixMetric().
 *
 * $SEEALSO$
 * GtIsFontFixMetric
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsFontFixMetric();

   GtSetFontFixMetric( T );
   printf( "Font Fix Metric state: %s\n", GtIsFontFixMetric() ? "on" : "off" );
   GtSetFontFixMetric( previous );

   return 0;
}
