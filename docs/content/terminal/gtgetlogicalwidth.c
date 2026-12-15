/*
 * $DOC$
 * $NAME$
 * GtGetLogicalWidth
 *
 * $ONELINER$
 * Get the width for logical drawing dimensions
 *
 * $SYNTAX$
 * int GtGetLogicalWidth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The width in logical pixels of the drawing surface before display scaling.
 *
 * $DESCRIPTION$
 * Read GtGetLogicalHeight() for the other dimension. Use GtGetOutputWidth() when you need the related measurement.
 *
 * $SEEALSO$
 * GtGetLogicalHeight, GtGetOutputWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Logical drawing dimensions, width (logical pixels): %d\n", GtGetLogicalWidth() );

   return 0;
}
