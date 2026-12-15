/*
 * $DOC$
 * $NAME$
 * Int
 *
 * $ONELINER$
 * Cut the fraction off a number
 *
 * $SYNTAX$
 * double Int( double number );
 *
 * $ARGUMENTS$
 * `number` - Any number.
 *
 * $RETURNS$
 * The whole part of the number.
 *
 * $DESCRIPTION$
 * The fraction is cut off toward 0 and nothing is rounded: `Int( 2.7 )` is 2 and `Int( -2.7 )` is -2. To round to the nearest whole number use `Round()`.
 *
 * $SEEALSO$
 * Round, Abs, Mod
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   double minutes = 135;

   printf( "%.0f h %.0f min\n", Int( minutes / 60 ), Mod( minutes, 60 ) );
   return 0;
}
