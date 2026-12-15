/*
 * $DOC$
 * $NAME$
 * DevOutPictN
 *
 * $ONELINER$
 * Write a number through a formatting picture
 *
 * $SYNTAX$
 * void DevOutPictN( double value, const char *picture, const char *color );
 *
 * $ARGUMENTS$
 * `value`   - Number to format.
 * `picture` - Formatting picture passed to `TransformN()`. `NULL` uses its default formatting.
 * `color`   - Color string for this output, or `NULL` to keep the current color.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Formats the value with `TransformN()` and writes the result at the current cursor position through `DevOut()`. Use `DevPos()` to position the cursor before writing.
 *
 * $SEEALSO$
 * TransformN, DevOut, DevPos
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DevPos( 2, 4 );
   DevOutPictN( 1234.5, "999,999.99", NULL );
   Inkey( 0, NIL );
   return 0;
}
