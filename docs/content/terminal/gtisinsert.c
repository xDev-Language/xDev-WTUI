/*
 * $DOC$
 * $NAME$
 * GtIsInsert
 *
 * $ONELINER$
 * Check whether Insert mode is on
 *
 * $SYNTAX$
 * xBool GtIsInsert( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if Insert mode is on, otherwise F.
 *
 * $DESCRIPTION$
 * Reads or changes the Insert bit in the driver’s keyboard state.
 *
 * $SEEALSO$
 * GtSetInsert
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Insert state: %s\n", GtIsInsert() ? "on" : "off" );

   return 0;
}
