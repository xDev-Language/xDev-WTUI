/*
 * $DOC$
 * $NAME$
 * Asc
 *
 * $ONELINER$
 * Get the code of the first character of a string
 *
 * $SYNTAX$
 * int Asc( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 text. Only its first character is read.
 *
 * $RETURNS$
 * The Unicode code point of the first character. 0 for `NULL` or an empty string, 0xFFFD when the text starts with a byte that is not valid UTF-8.
 *
 * $DESCRIPTION$
 * For ASCII text the result is the ASCII code, as in xBase. A character outside ASCII takes several bytes of UTF-8 and still gives one code. `Chr()` does the opposite.
 *
 * $SEEALSO$
 * Chr, Len
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "A is %d\n", Asc( "A" ) );
   printf( "The first character of \"Hello\" is %d\n", Asc( "Hello" ) );
   return 0;
}
