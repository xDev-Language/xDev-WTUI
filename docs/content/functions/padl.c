/*
 * $DOC$
 * $NAME$
 * PadL
 *
 * $ONELINER$
 * Pad the left side of a string to a fixed character width
 *
 * $SYNTAX$
 * const char *PadL( const char *text, int length, const char *fill );
 *
 * $ARGUMENTS$
 * `text`   - UTF-8 text to pad. `NULL` is treated as an empty string.
 * `length` - Target width in characters. A value of 0 or less returns an empty string.
 * `fill`   - String whose first character is used for padding. `NULL` or an empty string uses a space.
 *
 * $RETURNS$
 * The padded or shortened string. The result remains valid until the next `PadL()` call.
 *
 * $DESCRIPTION$
 * Padding goes before the text, so texts of different lengths end in the same column, as numbers in a table do. Text wider than `length` is cut to its first `length` characters.
 *
 * $SEEALSO$
 * PadR, PadC, Len
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Invoice %s\n", PadL( "42", 6, "0" ) );
   return 0;
}
