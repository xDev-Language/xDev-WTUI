/*
 * $DOC$
 * $NAME$
 * GtGetScreenWidth
 *
 * $ONELINER$
 * Get the width for terminal screen dimensions
 *
 * $SYNTAX$
 * int GtGetScreenWidth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The width in pixels of the WTUI screen, in the driver’s screen coordinate units.
 *
 * $DESCRIPTION$
 * Read GtGetScreenHeight() for the other dimension. Use GtGetLogicalWidth() when you need the related measurement.
 *
 * $SEEALSO$
 * GtGetScreenHeight, GtGetLogicalWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Terminal screen dimensions, width (pixels): %d\n", GtGetScreenWidth() );

   return 0;
}
