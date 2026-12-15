/*
 * $DOC$
 * $NAME$
 * GtGetDesktopWidth
 *
 * $ONELINER$
 * Get the width for desktop dimensions
 *
 * $SYNTAX$
 * int GtGetDesktopWidth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The width in pixels for the desktop reported by the driver.
 *
 * $DESCRIPTION$
 * Read GtGetDesktopHeight() for the other dimension. Use GtGetDesktopCols() when you need the related measurement.
 *
 * $SEEALSO$
 * GtGetDesktopHeight, GtGetDesktopCols
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Desktop dimensions, width (pixels): %d\n", GtGetDesktopWidth() );

   return 0;
}
