/*
 * $DOC$
 * $NAME$
 * Space
 *
 * $ONELINER$
 * Make a string of spaces
 *
 * $SYNTAX$
 * const char *Space( int count );
 *
 * $ARGUMENTS$
 * `count` - Number of spaces.
 *
 * $RETURNS$
 * A string of `count` spaces. An empty string for a count of 0 or less. The result remains valid until the next `Space()` call.
 *
 * $DESCRIPTION$
 * Use it to indent text or to clear a field of a known width. For another character use `Replicate()`.
 *
 * $SEEALSO$
 * Replicate, PadR, PadL
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Name:%sAnna\n", Space( 8 ) );
   return 0;
}
