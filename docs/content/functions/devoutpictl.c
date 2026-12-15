/*
 * $DOC$
 * $NAME$
 * DevOutPictL
 *
 * $ONELINER$
 * Write a logical value through a formatting picture
 *
 * $SYNTAX$
 * void DevOutPictL( xBool value, const char *picture, const char *color );
 *
 * $ARGUMENTS$
 * `value`   - Logical value `T` or `F`.
 * `picture` - Formatting picture passed to `TransformL()`. `NULL` uses its default formatting.
 * `color`   - Color string for this output, or `NULL` to keep the current color.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Formats the value with `TransformL()` and writes the result at the current cursor position through `DevOut()`. Use `DevPos()` to position the cursor before writing.
 *
 * $SEEALSO$
 * TransformL, DevOut, DevPos
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DevPos( 2, 4 );
   DevOutPictL( T, "Y", NULL );
   Inkey( 0, NIL );
   return 0;
}
