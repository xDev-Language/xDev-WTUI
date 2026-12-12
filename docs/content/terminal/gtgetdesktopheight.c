/*
 * $DOC$
 * $NAME$
 * GtGetDesktopHeight
 *
 * $ONELINER$
 * Get the height for desktop dimensions
 *
 * $SYNTAX$
 * int GtGetDesktopHeight( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The height in pixels for the desktop reported by the driver.
 *
 * $DESCRIPTION$
 * Read GtGetDesktopWidth() for the other dimension. Use GtGetDesktopRows() when you need the related measurement.
 *
 * $SEEALSO$
 * GtGetDesktopWidth, GtGetDesktopRows
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Desktop dimensions, height (pixels): %d\n", GtGetDesktopHeight() );

   return 0;
}
