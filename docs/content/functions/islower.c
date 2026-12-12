/*
 * $DOC$
 * $NAME$
 * IsLower
 *
 * $ONELINER$
 * Determine if the first character of a string is a lowercase letter
 *
 * $SYNTAX$
 * xBool IsLower( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 text. Only its first character is tested.
 *
 * $RETURNS$
 * T when the first character is a lowercase letter, F otherwise and for `NULL` or an empty string.
 *
 * $DESCRIPTION$
 * The letters are the same as for `IsAlpha()`. The three lowercase letters that have no uppercase form, U+00DF, U+0138 and U+0149, count as lowercase too.
 *
 * $SEEALSO$
 * IsUpper, IsAlpha, IsDigit, Lower
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "\"apple\": %s\n", IsLower( "apple" ) ? "lowercase" : "not lowercase" );
   printf( "\"Apple\": %s\n", IsLower( "Apple" ) ? "lowercase" : "not lowercase" );
   return 0;
}
