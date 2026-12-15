/*
 * $DOC$
 * $NAME$
 * Replicate
 *
 * $ONELINER$
 * Repeat a string a specified number of times
 *
 * $SYNTAX$
 * const char *Replicate( const char *text, int count );
 *
 * $ARGUMENTS$
 * `text`  - Text to repeat. `NULL` or empty text produces an empty result.
 * `count` - Number of repetitions. A value of 0 or less produces an empty result.
 *
 * $RETURNS$
 * The repeated text. The result remains valid until the next `Replicate()` call.
 *
 * $DESCRIPTION$
 * Each copy contains the entire string. This is useful for constructing separators and fills from either a single character or a longer pattern.
 *
 * $SEEALSO$
 * PadC, PadR, Len
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( Replicate( "-=", 8 ) );
   return 0;
}
