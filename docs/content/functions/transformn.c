/*
 * $DOC$
 * $NAME$
 * TransformN
 *
 * $ONELINER$
 * Format a number using an xBase picture
 *
 * $SYNTAX$
 * const char *TransformN( double value, const char *picture );
 *
 * $ARGUMENTS$
 * `value`   - Number to format.
 * `picture` - Numeric template and optional leading directives. `NULL` uses the default numeric width and precision.
 *
 * $RETURNS$
 * The formatted number. The result remains valid until the next `TransformN()` call.
 *
 * $DESCRIPTION$
 * Use digit slots such as `9` and a decimal point to control precision. A template such as `999,999.99` inserts grouping punctuation and displays two decimal places. `@E` exchanges the decimal point and the grouping comma, and `@Z` blanks a zero value.
 *
 * With no numeric template, `_SET_DECIMALS` supplies the precision for fractional numbers or when `_SET_FIXED` is enabled. Use `Str()` for explicit width and precision without writing a template.
 *
 * $SEEALSO$
 * DevOutPictN, Str, Set, TransformC, TransformD, TransformL
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "[%s]\n", TransformN( 1234.5, "999,999.99" ) );
   return 0;
}
