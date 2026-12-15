/*
 * $DOC$
 * $NAME$
 * GtGetDisplayScale
 *
 * $ONELINER$
 * Get the display scale
 *
 * $SYNTAX$
 * double GtGetDisplayScale( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The display scaling factor reported by the driver.
 *
 * $DESCRIPTION$
 * Reports the scale of the display associated with the window. For example, on WVT, 144 DPI gives a scale of 1.5.
 *
 * $SEEALSO$
 * GtGetContentScale, GtGetPixelDensity
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Display scale: %.2f\n", GtGetDisplayScale() );

   return 0;
}
