/*
 * $DOC$
 * $NAME$
 * GtGetWindowHeight
 *
 * $ONELINER$
 * Get the height for window client dimensions
 *
 * $SYNTAX$
 * int GtGetWindowHeight( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The height in window coordinates of the client area.
 *
 * $DESCRIPTION$
 * Read GtGetWindowWidth() for the other dimension. Use GtGetOutputHeight() when you need the related measurement.
 *
 * $SEEALSO$
 * GtGetWindowWidth, GtGetOutputHeight
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Window client dimensions, height (window coordinates): %d\n", GtGetWindowHeight() );

   return 0;
}
