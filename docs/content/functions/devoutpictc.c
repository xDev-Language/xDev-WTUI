/*
 * $DOC$
 * $NAME$
 * DevOutPictC
 *
 * $ONELINER$
 * Write text through a formatting picture
 *
 * $SYNTAX$
 * void DevOutPictC( const char *value, const char *picture, const char *color );
 *
 * $ARGUMENTS$
 * `value`   - UTF-8 text to format. `NULL` is treated as an empty string.
 * `picture` - Formatting picture passed to `TransformC()`. `NULL` uses its default formatting.
 * `color`   - Color string for this output, or `NULL` to keep the current color.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Formats the value with `TransformC()` and writes the result at the current cursor position through `DevOut()`. Use `DevPos()` to position the cursor before writing.
 *
 * $SEEALSO$
 * TransformC, DevOut, DevPos
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DevPos( 2, 4 );
   DevOutPictC( "Heading", "@!", NULL );
   Inkey( 0, NIL );
   return 0;
}
