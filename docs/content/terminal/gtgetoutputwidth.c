/*
 * $DOC$
 * $NAME$
 * GtGetOutputWidth
 *
 * $ONELINER$
 * Get the width for rendering output dimensions
 *
 * $SYNTAX$
 * int GtGetOutputWidth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The width in output pixels of the render target or framebuffer.
 *
 * $DESCRIPTION$
 * Read GtGetOutputHeight() for the other dimension. Use GtGetWindowWidth() when you need the related measurement.
 *
 * $SEEALSO$
 * GtGetOutputHeight, GtGetWindowWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Rendering output dimensions, width (output pixels): %d\n", GtGetOutputWidth() );

   return 0;
}
