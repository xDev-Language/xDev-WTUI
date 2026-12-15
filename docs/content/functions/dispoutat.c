/*
 * $DOC$
 * $NAME$
 * DispOutAt
 *
 * $ONELINER$
 * Write text at a terminal row and column
 *
 * $SYNTAX$
 * void DispOutAt( int row, int col, const char *text, const char *color );
 *
 * $ARGUMENTS$
 * `row`   - Zero-based screen row. Negative values are treated as zero.
 * `col`   - Zero-based screen column. Negative values are treated as zero.
 * `text`  - Text to display. `NULL` is treated as an empty string.
 * `color` - Color string for this output, or `NULL` to use the current color.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Equivalent to positioning the cursor with `SetPos()` and writing with `DispOut()`. The cursor stays after the displayed text.
 *
 * $SEEALSO$
 * DispOut, SetPos, AtPrompt
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DispOutAt( 2, 4, "Ready", "W+/B" );
   Inkey( 0, NIL );
   return 0;
}
