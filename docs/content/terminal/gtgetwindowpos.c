/*
 * $DOC$
 * $NAME$
 * GtGetWindowPos
 *
 * $ONELINER$
 * Get the window position
 *
 * $SYNTAX$
 * void GtGetWindowPos( int *x, int *y );
 *
 * $ARGUMENTS$
 * `x` - points to an integer that receives the horizontal coordinate on the desktop.
 * `y` - points to an integer that receives the vertical coordinate on the desktop.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Read and save the two coordinates before temporarily moving the window with GtSetWindowPos().
 *
 * $SEEALSO$
 * GtSetWindowPos
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   int x, y;

   GtGetWindowPos( &x, &y );
   printf( "x=%d, y=%d\n", x, y );

   return 0;
}
