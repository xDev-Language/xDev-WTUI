/*
 * $DOC$
 * $NAME$
 * GtGetOutputHeight
 *
 * $ONELINER$
 * Get the height for rendering output dimensions
 *
 * $SYNTAX$
 * int GtGetOutputHeight( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The height in output pixels of the render target or framebuffer.
 *
 * $DESCRIPTION$
 * Read GtGetOutputWidth() for the other dimension. Use GtGetWindowHeight() when you need the related measurement.
 *
 * $SEEALSO$
 * GtGetOutputWidth, GtGetWindowHeight
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Rendering output dimensions, height (output pixels): %d\n", GtGetOutputHeight() );

   return 0;
}
