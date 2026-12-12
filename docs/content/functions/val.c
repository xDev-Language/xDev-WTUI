/*
 * $DOC$
 * $NAME$
 * Val
 *
 * $ONELINER$
 * Convert a string of digits to a number
 *
 * $SYNTAX$
 * double Val( const char *text );
 *
 * $ARGUMENTS$
 * `text` - Text that begins with a number.
 *
 * $RETURNS$
 * The number at the beginning of the text. 0 when the text does not begin with a number or is `NULL`.
 *
 * $DESCRIPTION$
 * The number may have spaces in front, a sign, digits, a point and digits after it. Reading stops at the first other character, so a unit after the number does no harm. The decimal point is always `.`, whatever the locale of the system.
 *
 * $SEEALSO$
 * Str, IsDigit
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%.2f\n", Val( "12.50 EUR" ) );
   printf( "%.2f\n", Val( "  -3" ) );
   printf( "%.2f\n", Val( "none" ) );
   return 0;
}
