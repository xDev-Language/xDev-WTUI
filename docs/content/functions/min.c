/*
 * $DOC$
 * $NAME$
 * Min
 *
 * $ONELINER$
 * Return the smaller of two signed 64-bit integers
 *
 * $SYNTAX$
 * int64_t Min( int64_t left, int64_t right );
 *
 * $ARGUMENTS$
 * `left`  - First integer to compare.
 * `right` - Second integer to compare.
 *
 * $RETURNS$
 * The lesser value.
 *
 * $DESCRIPTION$
 * Use `Min()` to impose an upper bound. Pair it with `Max()` to keep a value inside a range.
 *
 * $SEEALSO$
 * Max
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <inttypes.h>
#include <stdio.h>

int main( void )
{
   int64_t requested = 125;

   printf( "%" PRId64 "\n", Min( requested, 100 ) );
   return 0;
}
