/*
 * $DOC$
 * $NAME$
 * GtKeyChar
 *
 * $ONELINER$
 * Convert an input key code to UTF-8
 *
 * $SYNTAX$
 * const char *GtKeyChar( int key );
 *
 * $ARGUMENTS$
 * `key` - is an input key code, such as a value returned by `Inkey()`.
 *
 * $RETURNS$
 * The UTF-8 character, or an empty string for a key without a character.
 *
 * $DESCRIPTION$
 * Accepts printable ASCII and values carrying a Unicode character. The next call replaces the returned string.
 *
 * $OUTPUT$
 * A
 *
 * $SEEALSO$
 * Inkey, LastKey
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( GtKeyChar( 'A' ) );

   return 0;
}
