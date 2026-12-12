/*
 * $DOC$
 * $NAME$
 * IsAlpha
 *
 * $ONELINER$
 * Determine if the first character of a string is a letter
 *
 * $SYNTAX$
 * xBool IsAlpha( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 text. Only its first character is tested.
 *
 * $RETURNS$
 * T when the first character is a letter, F otherwise and for `NULL` or an empty string.
 *
 * $DESCRIPTION$
 * The letters are those that `Upper()` and `Lower()` know: ASCII, Latin-1, Latin Extended-A with the Polish letters, Greek and Cyrillic. The answer does not depend on the locale of the system.
 *
 * $SEEALSO$
 * IsDigit, IsLower, IsUpper, Upper, Lower
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "\"Apple\": %s\n", IsAlpha( "Apple" ) ? "starts with a letter" : "does not start with a letter" );
   printf( "\"7 days\": %s\n", IsAlpha( "7 days" ) ? "starts with a letter" : "does not start with a letter" );
   return 0;
}
