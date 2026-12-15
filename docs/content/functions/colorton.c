/*
 * $DOC$
 * $NAME$
 * ColorToN
 *
 * $ONELINER$
 * Convert a color pair to its numeric terminal attribute
 *
 * $SYNTAX$
 * int ColorToN( const char *color );
 *
 * $ARGUMENTS$
 * `color` - xBase color string, such as `W+/B`. Only the first color pair is read.
 *
 * $RETURNS$
 * The numeric color attribute, or -1 if `color` is `NULL` or invalid.
 *
 * $DESCRIPTION$
 * The attribute encodes the foreground and background together. `NToColor()` converts an attribute back to a color pair.
 *
 * $SEEALSO$
 * NToColor, SetColor, ColorSelect
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%d\n", ColorToN( "W+/B" ) );
   return 0;
}
