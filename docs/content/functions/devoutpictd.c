/*
 * $DOC$
 * $NAME$
 * DevOutPictD
 *
 * $ONELINER$
 * Write a date through a formatting picture
 *
 * $SYNTAX$
 * void DevOutPictD( int value, const char *picture, const char *color );
 *
 * $ARGUMENTS$
 * `value`   - Date value, such as one returned by `Date()` or `CToD()`.
 * `picture` - Formatting picture passed to `TransformD()`. `NULL` uses its default formatting.
 * `color`   - Color string for this output, or `NULL` to keep the current color.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Formats the value with `TransformD()` and writes the result at the current cursor position through `DevOut()`. Use `DevPos()` to position the cursor before writing.
 *
 * $SEEALSO$
 * TransformD, DevOut, DevPos
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DevPos( 2, 4 );
   DevOutPictD( Date(), NULL, NULL );
   Inkey( 0, NIL );
   return 0;
}
