/*
 * $DOC$
 * $NAME$
 * GtGetContentScale
 *
 * $ONELINER$
 * Get the content scale
 *
 * $SYNTAX$
 * double GtGetContentScale( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The content scaling factor reported by the driver.
 *
 * $DESCRIPTION$
 * Reports the scale the backend applies to UI content in window coordinates. On GLFW, the content scale accounts for the ratio of output pixels to window coordinates.
 *
 * $SEEALSO$
 * GtGetDisplayScale, GtGetPixelDensity
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Content scale: %.2f\n", GtGetContentScale() );

   return 0;
}
