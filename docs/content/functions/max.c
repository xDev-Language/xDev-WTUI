/*
 * $DOC$
 * $NAME$
 * Max
 *
 * $ONELINER$
 * Return the larger of two signed 64-bit integers
 *
 * $SYNTAX$
 * int64_t Max( int64_t left, int64_t right );
 *
 * $ARGUMENTS$
 * `left`  - First integer to compare.
 * `right` - Second integer to compare.
 *
 * $RETURNS$
 * The greater value.
 *
 * $DESCRIPTION$
 * Use `Max()` to impose a lower bound. Pair it with `Min()` to keep a value inside a range.
 *
 * $SEEALSO$
 * Min
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <inttypes.h>
#include <stdio.h>

int main( void )
{
   int64_t requested = -4;

   printf( "%" PRId64 "\n", Max( 0, requested ) );
   return 0;
}
