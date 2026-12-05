/*
 * $DOC$
 * $NAME$
 * Stuff
 *
 * $ONELINER$
 * Replace a span of characters in a string
 *
 * $SYNTAX$
 * const char *Stuff( const char *text, int start, int count, const char *insert );
 *
 * $ARGUMENTS$
 * `text`   - UTF-8 text to edit. `NULL` is treated as an empty string.
 * `start`  - One-based insertion position. 0 or 1 starts at the beginning. A negative position or one past the end inserts at the end.
 * `count`  - Number of characters to remove. Zero inserts without removal. A negative count removes through the end.
 * `insert` - Text to insert. `NULL` is treated as an empty string.
 *
 * $RETURNS$
 * The edited string. The result remains valid until the next `Stuff()` call.
 *
 * $DESCRIPTION$
 * Positions and deletion counts are measured in UTF-8 characters. Use an empty insertion for deletion or a count of zero to keep all the original text.
 *
 * $SEEALSO$
 * Len, SubStr, At
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( Stuff( "Order #0000", 8, 4, "0042" ) );
   return 0;
}
