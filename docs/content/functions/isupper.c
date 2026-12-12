/*
 * $DOC$
 * $NAME$
 * IsUpper
 *
 * $ONELINER$
 * Determine if the first character of a string is an uppercase letter
 *
 * $SYNTAX$
 * xBool IsUpper( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 text. Only its first character is tested.
 *
 * $RETURNS$
 * T when the first character is an uppercase letter, F otherwise and for `NULL` or an empty string.
 *
 * $DESCRIPTION$
 * The letters are the same as for `IsAlpha()`. A digit or a punctuation mark gives F from both `IsUpper()` and `IsLower()`.
 *
 * $SEEALSO$
 * IsLower, IsAlpha, IsDigit, Upper
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "\"Apple\": %s\n", IsUpper( "Apple" ) ? "uppercase" : "not uppercase" );
   printf( "\"apple\": %s\n", IsUpper( "apple" ) ? "uppercase" : "not uppercase" );
   return 0;
}
