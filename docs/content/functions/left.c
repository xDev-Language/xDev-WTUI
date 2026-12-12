/*
 * $DOC$
 * $NAME$
 * Left
 *
 * $ONELINER$
 * Extract characters from the beginning of a string
 *
 * $SYNTAX$
 * const char *Left( const char *text, int count );
 *
 * $ARGUMENTS$
 * `text`  - UTF-8 text.
 * `count` - Number of characters to take.
 *
 * $RETURNS$
 * The first `count` characters. An empty string for a count of 0 or less and for `NULL`. The result remains valid until the next `Left()` call.
 *
 * $DESCRIPTION$
 * The count is in characters, not in bytes, so a text with letters outside ASCII is cut between characters. A count that is not less than the length gives the whole text.
 *
 * $SEEALSO$
 * Right, SubStr, Len
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%s\n", Left( "Hello world", 5 ) );
   return 0;
}
