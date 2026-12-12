/*
 * $DOC$
 * $NAME$
 * PadR
 *
 * $ONELINER$
 * Pad the right side of a string to a fixed character width
 *
 * $SYNTAX$
 * const char *PadR( const char *text, int length, const char *fill );
 *
 * $ARGUMENTS$
 * `text`   - UTF-8 text to pad. `NULL` is treated as an empty string.
 * `length` - Target width in characters. A value of 0 or less returns an empty string.
 * `fill`   - String whose first character is used for padding. `NULL` or an empty string uses a space.
 *
 * $RETURNS$
 * The padded or shortened string. The result remains valid until the next `PadR()` call.
 *
 * $DESCRIPTION$
 * Padding goes after the text so labels of different lengths start in the same column. Text wider than `length` is truncated at a UTF-8 character boundary.
 *
 * $SEEALSO$
 * PadC, Len, LTrim
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%s %d\n", PadR( "Total", 12, "." ), 42 );
   return 0;
}
