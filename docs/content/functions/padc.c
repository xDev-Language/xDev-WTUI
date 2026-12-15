/*
 * $DOC$
 * $NAME$
 * PadC
 *
 * $ONELINER$
 * Center a string within a fixed character width
 *
 * $SYNTAX$
 * const char *PadC( const char *text, int length, const char *fill );
 *
 * $ARGUMENTS$
 * `text`   - UTF-8 text to center. `NULL` is treated as an empty string.
 * `length` - Target width in characters. A value of 0 or less returns an empty string.
 * `fill`   - String whose first character is used for padding. `NULL` or an empty string uses a space.
 *
 * $RETURNS$
 * The centered or shortened string. The result remains valid until the next `PadC()` call.
 *
 * $DESCRIPTION$
 * When the padding count is odd, the right side receives the extra character. Text wider than `length` is truncated at a UTF-8 character boundary.
 *
 * $SEEALSO$
 * PadR, Len, LTrim
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "[%s]\n", PadC( "Title", 12, "." ) );
   return 0;
}
