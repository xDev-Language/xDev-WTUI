/*
 * $DOC$
 * $NAME$
 * GtIsBordered
 *
 * $ONELINER$
 * Check whether the window uses decorations
 *
 * $SYNTAX$
 * xBool GtIsBordered( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the window uses decorations, otherwise F.
 *
 * $DESCRIPTION$
 * Controls the driver’s window frame and title bar.
 *
 * $SEEALSO$
 * GtSetBordered
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Bordered state: %s\n", GtIsBordered() ? "on" : "off" );

   return 0;
}
