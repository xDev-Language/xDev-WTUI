/*
 * $DOC$
 * $NAME$
 * GtGetWindowOpacity
 *
 * $ONELINER$
 * Get the window opacity
 *
 * $SYNTAX$
 * double GtGetWindowOpacity( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The current opacity reported by the driver.
 *
 * $DESCRIPTION$
 * The range is 0.0 for transparent through 1.0 for opaque on drivers that implement opacity. Use GtSetWindowOpacity() to request a change.
 *
 * $SEEALSO$
 * GtSetWindowOpacity
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Window opacity: %.2f\n", GtGetWindowOpacity() );

   return 0;
}
