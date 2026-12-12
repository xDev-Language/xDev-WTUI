/*
 * $DOC$
 * $NAME$
 * Round
 *
 * $ONELINER$
 * Round a number to a given number of decimal places
 *
 * $SYNTAX$
 * double Round( double number, int decimals );
 *
 * $ARGUMENTS$
 * `number`   - The number to round.
 * `decimals` - Decimal places to keep. `NIL` is 0. A negative value rounds to tens (-1), hundreds (-2) and so on.
 *
 * $RETURNS$
 * The rounded number.
 *
 * $DESCRIPTION$
 * A half is rounded away from 0, the same way as in `Str()`, so `Round( 2.5, 0 )` is 3 and `Round( -2.5, 0 )` is -3. The rounding corrects the small binary error of a `double`, so `Round( 1.005, 2 )` is 1.01. Still, round an amount once, at the end of a calculation, and not after each step.
 *
 * $SEEALSO$
 * Int, Str, Abs
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%.2f\n", Round( 3.14159, 2 ) );
   printf( "%.0f\n", Round( 2.5, NIL ) );
   printf( "%.0f\n", Round( 1234, -2 ) );
   return 0;
}
