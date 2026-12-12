/*
 * $DOC$
 * $NAME$
 * Log
 *
 * $ONELINER$
 * Calculate the natural logarithm of a number
 *
 * $SYNTAX$
 * double Log( double number );
 *
 * $ARGUMENTS$
 * `number` - A number greater than 0.
 *
 * $RETURNS$
 * The logarithm of the number to the base e. `-HUGE_VAL` for 0 and `NAN` for a negative number.
 *
 * $DESCRIPTION$
 * The inverse of `Exp()`. For a logarithm to another base divide two results: the logarithm of `x` to the base 10 is `Log( x ) / Log( 10 )`.
 *
 * $SEEALSO$
 * Exp, Sqrt
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "ln 10 = %.5f\n", Log( 10 ) );
   printf( "log10 1000 = %.0f\n", Log( 1000 ) / Log( 10 ) );
   return 0;
}
