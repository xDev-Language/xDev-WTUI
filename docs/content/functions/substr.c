/*
 * $DOC$
 * $NAME$
 * SubStr
 *
 * $ONELINER$
 * Extract a range of UTF-8 characters from a string
 *
 * $SYNTAX$
 * const char *SubStr( const char *text, int start, int count );
 *
 * $ARGUMENTS$
 * `text`  - UTF-8 text to extract from. `NULL` is treated as an empty string.
 * `start` - One-based starting position. Zero starts at the first character. Negative positions count back from the end, with -1 meaning the last character.
 * `count` - Maximum number of characters. `NIL` takes the rest of the text. Other values of 0 or less return an empty string.
 *
 * $RETURNS$
 * The extracted string. The result remains valid until the next `SubStr()` call.
 *
 * $DESCRIPTION$
 * A start before the first character is clamped to the beginning. A start past the end returns an empty string. A count extending past the end stops at the last character.
 *
 * $SEEALSO$
 * Right, Len, At, Stuff
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( SubStr( "INV-2026-0042", 5, 4 ) );
   puts( SubStr( "INV-2026-0042", -4, NIL ) );
   return 0;
}
