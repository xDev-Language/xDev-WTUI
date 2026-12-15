/*
 * $DOC$
 * $NAME$
 * Str
 *
 * $ONELINER$
 * Format a number as a right-aligned string
 *
 * $SYNTAX$
 * const char *Str( double number, int length, int decimals );
 *
 * $ARGUMENTS$
 * `number`   - Number to convert.
 * `length`   - Total output width, including any sign and decimal point. `NIL` or a value below 1 uses the default width.
 * `decimals` - Requested decimal places. A negative value uses 0 and a value above 255 uses 255. `NIL` uses 0 with an explicit width or the default number format when width is also omitted.
 *
 * $RETURNS$
 * A right-aligned string. If the rounded integer part cannot fit, the width is filled with asterisks. The result remains valid until the next `Str()` call.
 *
 * $DESCRIPTION$
 * With omitted width and precision, formatting follows the numeric defaults used by `TransformN()`, including `_SET_DECIMALS` and `_SET_FIXED`. If there is insufficient space for the requested precision, the function tries fewer decimal places. Use `LTrim()` to remove leading padding.
 *
 * $SEEALSO$
 * TransformN, LTrim, Set
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "[%s]\n", Str( 42.375, 8, 2 ) );
   return 0;
}
