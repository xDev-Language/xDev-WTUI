/*
 * $DOC$
 * $NAME$
 * Mod
 *
 * $ONELINER$
 * Get the remainder of a division
 *
 * $SYNTAX$
 * double Mod( double dividend, double divisor );
 *
 * $ARGUMENTS$
 * `dividend` - The number to divide.
 * `divisor`  - The number to divide by.
 *
 * $RETURNS$
 * The remainder. `dividend` itself when `divisor` is 0.
 *
 * $DESCRIPTION$
 * The remainder has the sign of the divisor: `Mod( -7, 3 )` is 2 and `Mod( 7, -3 )` is -2. This differs from the `%` operator of C and of xBase, whose result has the sign of the dividend. With a positive divisor the result is never negative, which suits positions that wrap around.
 *
 * $SEEALSO$
 * Int, Round, Abs
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Mod( 7, 3 )  = %.0f\n", Mod( 7, 3 ) );
   printf( "Mod( -7, 3 ) = %.0f\n", Mod( -7, 3 ) );

   /* One step back from the first of 5 items wraps to the last one */
   printf( "Before item 0 comes item %.0f\n", Mod( 0 - 1, 5 ) );
   return 0;
}
