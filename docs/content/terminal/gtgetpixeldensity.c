/*
 * $DOC$
 * $NAME$
 * GtGetPixelDensity
 *
 * $ONELINER$
 * Get the pixel density
 *
 * $SYNTAX$
 * double GtGetPixelDensity( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The output-pixel density reported by the driver.
 *
 * $DESCRIPTION$
 * On GLFW this is the number of framebuffer pixels per window-coordinate unit. A driver that draws directly in window pixels can report 1.0.
 *
 * $SEEALSO$
 * GtGetOutputWidth, GtGetWindowWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Pixel density: %.2f\n", GtGetPixelDensity() );

   return 0;
}
