/*
 * $DOC$
 * $NAME$
 * GtGetLogicalHeight
 *
 * $ONELINER$
 * Get the height for logical drawing dimensions
 *
 * $SYNTAX$
 * int GtGetLogicalHeight( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The height in logical pixels of the drawing surface before display scaling.
 *
 * $DESCRIPTION$
 * Read GtGetLogicalWidth() for the other dimension. Use GtGetOutputHeight() when you need the related measurement.
 *
 * $SEEALSO$
 * GtGetLogicalWidth, GtGetOutputHeight
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Logical drawing dimensions, height (logical pixels): %d\n", GtGetLogicalHeight() );

   return 0;
}
