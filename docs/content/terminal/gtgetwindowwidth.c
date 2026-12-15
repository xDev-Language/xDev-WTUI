/*
 * $DOC$
 * $NAME$
 * GtGetWindowWidth
 *
 * $ONELINER$
 * Get the width for window client dimensions
 *
 * $SYNTAX$
 * int GtGetWindowWidth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The width in window coordinates of the client area.
 *
 * $DESCRIPTION$
 * Read GtGetWindowHeight() for the other dimension. Use GtGetOutputWidth() when you need the related measurement.
 *
 * $SEEALSO$
 * GtGetWindowHeight, GtGetOutputWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Window client dimensions, width (window coordinates): %d\n", GtGetWindowWidth() );

   return 0;
}
