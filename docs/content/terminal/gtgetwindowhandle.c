/*
 * $DOC$
 * $NAME$
 * GtGetWindowHandle
 *
 * $ONELINER$
 * Get the native window handle
 *
 * $SYNTAX$
 * void *GtGetWindowHandle( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * A driver-specific handle or NULL if the driver supplies none.
 *
 * $DESCRIPTION$
 * The terminal owns the returned handle. Its representation depends on the active backend. Use it only with an API that accepts that backend’s handle type.
 *
 * $SEEALSO$
 * GtGetVersion
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Window handle: %p\n", GtGetWindowHandle() );

   return 0;
}
