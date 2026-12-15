/*
 * $DOC$
 * $NAME$
 * GtSetWindowOpacity
 *
 * $ONELINER$
 * Set the window opacity
 *
 * $SYNTAX$
 * void GtSetWindowOpacity( double opacity );
 *
 * $ARGUMENTS$
 * `opacity` - is a value from 0.0 (transparent) to 1.0 (opaque).
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Requests window opacity from the desktop backend. Use GtGetWindowOpacity() to read the effective setting.
 *
 * $SEEALSO$
 * GtGetWindowOpacity
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   double previous = GtGetWindowOpacity();

   GtSetWindowOpacity( 0.8 );
   printf( "Window opacity: %.2f\n", GtGetWindowOpacity() );
   Inkey( 2, NIL );
   GtSetWindowOpacity( previous );

   return 0;
}
