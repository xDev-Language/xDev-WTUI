/*
 * $DOC$
 * $NAME$
 * GtSetScreenSize
 *
 * $ONELINER$
 * Request a terminal screen size in pixels
 *
 * $SYNTAX$
 * void GtSetScreenSize( int width, int height );
 *
 * $ARGUMENTS$
 * `width`  - the requested horizontal size in pixels.
 * `height` - the requested vertical size in pixels.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * The driver may adjust the requested size to match its window and text-cell constraints. Use SetMode() to request a size in rows and columns.
 *
 * $SEEALSO$
 * GtGetScreenWidth, GtGetScreenHeight, SetMode
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   GtSetScreenSize( 720, 400 );
   printf( "Terminal screen: %d x %d\n", GtGetScreenWidth(), GtGetScreenHeight() );

   return 0;
}
