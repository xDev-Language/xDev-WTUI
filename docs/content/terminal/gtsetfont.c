/*
 * $DOC$
 * $NAME$
 * GtSetFont
 *
 * $ONELINER$
 * Set the text font or cell dimensions
 *
 * $SYNTAX$
 * void GtSetFont( const char *name, int height, int width );
 *
 * $ARGUMENTS$
 * `name`   - is the font name. Pass `NULL` or an empty string to keep the current name.
 * `height` - the requested cell height in pixels. Use 0 to keep the current height.
 * `width`  - the requested cell width in pixels. Use 0 to keep the current width.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Requests the changes from the active backend. Drivers with built-in fonts may keep their own font and metrics.
 *
 * $SEEALSO$
 * GtGetFontName, GtGetFontSize, GtGetFontWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   GtSetFont( NULL, 20, 10 );
   printf( "Text cell: %d x %d\n", GtGetFontWidth(), GtGetFontSize() );

   return 0;
}
