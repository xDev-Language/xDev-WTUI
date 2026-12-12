/*
 * $DOC$
 * $NAME$
 * Len
 *
 * $ONELINER$
 * Count UTF-8 characters in a string
 *
 * $SYNTAX$
 * int Len( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 string to measure. `NULL` is treated as empty text.
 *
 * $RETURNS$
 * The number of characters. An invalid UTF-8 byte counts as one character.
 *
 * $DESCRIPTION$
 * Use `Len()` for the character positions accepted by `At()`, `SubStr()`, and `Right()`. Use `strlen()` for a byte count and `ArrayLen()` for the length of an `ITEM` array.
 *
 * $SEEALSO$
 * At, SubStr, Right, ArrayLen
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%d\n", Len( "café" ) );
   return 0;
}
