/*
 * $DOC$
 * $NAME$
 * IsDigit
 *
 * $ONELINER$
 * Determine if the first character of a string is a digit
 *
 * $SYNTAX$
 * xBool IsDigit( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 text. Only its first character is tested.
 *
 * $RETURNS$
 * T when the first character is a digit from 0 to 9, F otherwise and for `NULL` or an empty string.
 *
 * $DESCRIPTION$
 * Use it to tell a number from a name before converting the text with `Val()`. A sign or a space in front of the number gives F.
 *
 * $SEEALSO$
 * IsAlpha, IsLower, IsUpper, Val
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *input = "42 items";

   if( IsDigit( input ) )
      printf( "The number is %.0f\n", Val( input ) );
   else
      printf( "Not a number\n" );

   return 0;
}
