/*
 * $DOC$
 * $NAME$
 * GtIsFontFixMetric
 *
 * $ONELINER$
 * Check whether characters use a fixed cell width
 *
 * $SYNTAX$
 * xBool GtIsFontFixMetric( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if characters use a fixed cell width, otherwise F.
 *
 * $DESCRIPTION$
 * Controls the fixed-width drawing metric used for each character in a text cell.
 *
 * $SEEALSO$
 * GtSetFontFixMetric
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Font Fix Metric state: %s\n", GtIsFontFixMetric() ? "on" : "off" );

   return 0;
}
