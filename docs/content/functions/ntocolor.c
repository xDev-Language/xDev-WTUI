/*
 * $DOC$
 * $NAME$
 * NToColor
 *
 * $ONELINER$
 * Convert a numeric terminal attribute to a color pair
 *
 * $SYNTAX$
 * const char *NToColor( int color, xBool chars );
 *
 * $ARGUMENTS$
 * `color` - Numeric color attribute from 0 through 255.
 * `chars` - `T` for color names such as `W+/B`, or `F` for decimal components such as `15/01`.
 *
 * $RETURNS$
 * A color string, or an empty string for an out-of-range attribute. The result remains valid until the next `NToColor()` call.
 *
 * $DESCRIPTION$
 * The decimal form uses two digits for each component. The low four bits are the foreground and the high four bits are the background. Use `ColorToN()` for the reverse conversion.
 *
 * $SEEALSO$
 * ColorToN, SetColor, ColorSelect
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( NToColor( 31, T ) );
   puts( NToColor( 31, F ) );
   return 0;
}
