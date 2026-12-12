/*
 * $DOC$
 * $NAME$
 * Right
 *
 * $ONELINER$
 * Take the last characters of a UTF-8 string
 *
 * $SYNTAX$
 * const char *Right( const char *text, int count );
 *
 * $ARGUMENTS$
 * `text`  - UTF-8 text to extract from. `NULL` is treated as empty text.
 * `count` - Number of trailing characters. Zero returns an empty string. A negative count or a count at least as large as the text length returns the whole string.
 *
 * $RETURNS$
 * A pointer to the requested suffix, or an empty string. A returned pointer into `text` remains valid while `text` does.
 *
 * $DESCRIPTION$
 * The start of the suffix is located at a UTF-8 character boundary. Use `SubStr()` if you need to supply a separate start and length.
 *
 * $SEEALSO$
 * SubStr, Len, At
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( Right( "Order #0042", 4 ) );
   return 0;
}
