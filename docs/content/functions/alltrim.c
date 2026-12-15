/*
 * $DOC$
 * $NAME$
 * AllTrim
 *
 * $ONELINER$
 * Remove the spaces at the beginning and at the end of a string
 *
 * $SYNTAX$
 * const char *AllTrim( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 text. `NULL` is treated as an empty string.
 *
 * $RETURNS$
 * The text without leading and trailing spaces. The result remains valid until the next `AllTrim()` call.
 *
 * $DESCRIPTION$
 * Only spaces are removed. Tabs and line ends stay, and so do the spaces inside the text. Copy the result before the next call when two trimmed texts are needed at the same time.
 *
 * $SEEALSO$
 * LTrim, RTrim, OsTrim
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "[%s]\n", AllTrim( "   Hello world   " ) );
   return 0;
}
