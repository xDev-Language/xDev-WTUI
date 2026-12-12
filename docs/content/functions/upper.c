/*
 * $DOC$
 * $NAME$
 * Upper
 *
 * $ONELINER$
 * Convert lowercase letters to uppercase
 *
 * $SYNTAX$
 * const char *Upper( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 text. `NULL` is treated as an empty string.
 *
 * $RETURNS$
 * The text in uppercase. The result remains valid until the next `Upper()` call.
 *
 * $DESCRIPTION$
 * Letters of ASCII, Latin-1, Latin Extended-A with the Polish letters, Greek and Cyrillic are converted, the same way with every locale of the system. Other characters stay as they are.
 *
 * $SEEALSO$
 * Lower, IsUpper, IsLower
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%s\n", Upper( "Hello world" ) );
   return 0;
}
