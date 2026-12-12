/*
 * $DOC$
 * $NAME$
 * At
 *
 * $ONELINER$
 * Find the first occurrence of a substring at or after a starting position
 *
 * $SYNTAX$
 * int At( const char *search, const char *text, int start );
 *
 * $ARGUMENTS$
 * `search` - UTF-8 substring to look for. `NULL` or an empty string returns 0.
 * `text`   - UTF-8 text to search. `NULL` is treated as empty text.
 * `start`  - One-based character position at which to start. `NIL` or a value below 1 starts at the beginning.
 *
 * $RETURNS$
 * The one-based character position of the match in `text`, or 0 if there is no match.
 *
 * $DESCRIPTION$
 * The search matches exact text and checks possible starts at UTF-8 character boundaries. To find a later occurrence, call `At()` again with a starting position after the previous match.
 *
 * $SEEALSO$
 * Len, Right, SubStr
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *text   = "café, café";
   int         first  = At( "café", text, NIL );
   int         second = At( "café", text, first + 1 );

   printf( "%d %d\n", first, second );
   return 0;
}
