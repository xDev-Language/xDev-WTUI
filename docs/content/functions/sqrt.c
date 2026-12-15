/*
 * $DOC$
 * $NAME$
 * Sqrt
 *
 * $ONELINER$
 * Calculate the square root of a number
 *
 * $SYNTAX$
 * double Sqrt( double number );
 *
 * $ARGUMENTS$
 * `number` - A number that is not negative.
 *
 * $RETURNS$
 * The square root. 0 for a negative number.
 *
 * $DESCRIPTION$
 * A negative number gives 0 and no error, as in xBase, so check the sign first when it matters.
 *
 * $SEEALSO$
 * Exp, Log, Abs
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   double width  = 3;
   double height = 4;

   printf( "Diagonal: %.2f\n", Sqrt( width * width + height * height ) );
   return 0;
}
