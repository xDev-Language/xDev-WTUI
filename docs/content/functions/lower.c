/*
 * $DOC$
 * $NAME$
 * Lower
 *
 * $ONELINER$
 * Convert uppercase letters to lowercase
 *
 * $SYNTAX$
 * const char *Lower( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 text. `NULL` is treated as an empty string.
 *
 * $RETURNS$
 * The text in lowercase. The result remains valid until the next `Lower()` call.
 *
 * $DESCRIPTION$
 * Letters of ASCII, Latin-1, Latin Extended-A with the Polish letters, Greek and Cyrillic are converted, the same way with every locale of the system. Other characters stay as they are. Compare two texts without regard to case by converting both, and copy the first result before the second call.
 *
 * $SEEALSO$
 * Upper, IsLower, IsUpper
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%s\n", Lower( "Hello WORLD" ) );
   return 0;
}
