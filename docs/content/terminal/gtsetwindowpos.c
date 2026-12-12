/*
 * $DOC$
 * $NAME$
 * GtSetWindowPos
 *
 * $ONELINER$
 * Move the window on the desktop
 *
 * $SYNTAX$
 * void GtSetWindowPos( int x, int y );
 *
 * $ARGUMENTS$
 * `x` - is the horizontal desktop coordinate.
 * `y` - is the vertical desktop coordinate.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Requests a new desktop position. Use GtGetWindowPos() to query the result on the current backend.
 *
 * $SEEALSO$
 * GtGetWindowPos
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   int x, y;

   GtGetWindowPos( &x, &y );
   GtSetWindowPos( 100, 100 );
   Inkey( 2, NIL );
   GtSetWindowPos( x, y );

   return 0;
}
