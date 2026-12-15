/*
 * $DOC$
 * $NAME$
 * StrTran
 *
 * $ONELINER$
 * Search and replace characters within a string
 *
 * $SYNTAX$
 * const char *StrTran( const char *text, const char *search, const char *replace, int start, int count );
 *
 * $ARGUMENTS$
 * `text`    - UTF-8 text. `NULL` is treated as an empty string.
 * `search`  - Text to look for. With `NULL` or an empty string nothing is replaced.
 * `replace` - Text to put in its place. `NULL` is an empty string, which removes `search`.
 * `start`   - The first occurrence to replace, counted from 1. `NIL` or a number less than 1 is the first one.
 * `count`   - How many occurrences to replace. `NIL` is all of them, 0 or less none.
 *
 * $RETURNS$
 * The text after the replacements. The result remains valid until the next `StrTran()` call.
 *
 * $DESCRIPTION$
 * The search is case sensitive and goes from the left. Occurrences do not overlap: the search continues after the replaced part. The result of one call may be the `text` of the next one, so several replacements can follow each other.
 *
 * $SEEALSO$
 * At, RAt, Stuff, SubStr
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%s\n", StrTran( "one, two, three", ", ", " / ", NIL, NIL ) );

   /* Only the second comma */
   printf( "%s\n", StrTran( "one, two, three", ",", ";", 2, 1 ) );
   return 0;
}
