/*
 * $DOC$
 * $NAME$
 * Exp
 *
 * $ONELINER$
 * Calculate e to a power
 *
 * $SYNTAX$
 * double Exp( double exponent );
 *
 * $ARGUMENTS$
 * `exponent` - The power to raise e to.
 *
 * $RETURNS$
 * e, about 2.71828, raised to `exponent`. `HUGE_VAL` when the result is too large for a `double`.
 *
 * $DESCRIPTION$
 * The inverse of `Log()`: `Exp( Log( x ) )` is `x` again, up to rounding. Use the pair for compound growth and for powers with a fractional exponent.
 *
 * $SEEALSO$
 * Log, Sqrt
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "e = %.5f\n", Exp( 1 ) );

   /* 2 to the power of 10 */
   printf( "2^10 = %.0f\n", Exp( 10 * Log( 2 ) ) );
   return 0;
}
