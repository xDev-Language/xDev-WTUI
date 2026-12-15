/*
 * $DOC$
 * $NAME$
 * GtGetScreenHeight
 *
 * $ONELINER$
 * Get the height for terminal screen dimensions
 *
 * $SYNTAX$
 * int GtGetScreenHeight( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The height in pixels of the WTUI screen, in the driver’s screen coordinate units.
 *
 * $DESCRIPTION$
 * Read GtGetScreenWidth() for the other dimension. Use GtGetLogicalHeight() when you need the related measurement.
 *
 * $SEEALSO$
 * GtGetScreenWidth, GtGetLogicalHeight
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Terminal screen dimensions, height (pixels): %d\n", GtGetScreenHeight() );

   return 0;
}
