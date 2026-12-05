/*
 * $DOC$
 * $NAME$
 * LTrim
 *
 * $ONELINER$
 * Remove leading spaces from a string
 *
 * $SYNTAX$
 * const char *LTrim( const char *text );
 *
 * $ARGUMENTS$
 * `text` - Text to trim. `NULL` is treated as empty text.
 *
 * $RETURNS$
 * A pointer to the remaining text, or an empty string for `NULL` or an all-space string.
 *
 * $DESCRIPTION$
 * Only leading space characters are skipped. Tabs and trailing spaces stay in the result. The returned pointer into `text` remains valid while the original string does.
 *
 * $SEEALSO$
 * PadC, PadR, Str
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "[%s]\n", LTrim( "   Ready " ) );
   return 0;
}
