/*
 * $DOC$
 * $NAME$
 * Chr
 *
 * $ONELINER$
 * Make a string of one character from its code
 *
 * $SYNTAX$
 * const char *Chr( int code );
 *
 * $ARGUMENTS$
 * `code` - Unicode code point of the character.
 *
 * $RETURNS$
 * The character as UTF-8 text. An empty string for a code of 0 or less. The result remains valid until the next `Chr()` call.
 *
 * $DESCRIPTION$
 * Use it for characters that are hard to type, such as box lines and arrows. A code that is not a character gives U+FFFD, the replacement character. Code 0 cannot be returned, because a text of C ends with it.
 *
 * $SEEALSO$
 * Asc, Replicate
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Code 65: %s\n", Chr( 65 ) );
   printf( "Code 0x2192: %s\n", Chr( 0x2192 ) );
   return 0;
}
