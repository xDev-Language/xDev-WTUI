/*
 * $DOC$
 * $NAME$
 * Abs
 *
 * $ONELINER$
 * Get the absolute value of a number
 *
 * $SYNTAX$
 * double Abs( double number );
 *
 * $ARGUMENTS$
 * `number` - Any number.
 *
 * $RETURNS$
 * The number without its sign.
 *
 * $DESCRIPTION$
 * Use it for the distance between two values when it does not matter which one is larger.
 *
 * $SEEALSO$
 * Int, Round, Max, Min
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   double planned = 120.5;
   double actual  = 134.0;

   printf( "Difference: %.2f\n", Abs( planned - actual ) );
   return 0;
}
