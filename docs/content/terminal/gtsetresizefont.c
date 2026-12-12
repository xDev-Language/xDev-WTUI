/*
 * $DOC$
 * $NAME$
 * GtSetResizeFont
 *
 * $ONELINER$
 * Choose whether resizing changes the text font
 *
 * $SYNTAX$
 * void GtSetResizeFont( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls whether the driver resizes the font while preserving the number of rows and columns. Check the resulting state with GtIsResizeFont().
 *
 * $SEEALSO$
 * GtIsResizeFont
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsResizeFont();

   GtSetResizeFont( T );
   printf( "Resize Font state: %s\n", GtIsResizeFont() ? "on" : "off" );
   GtSetResizeFont( previous );

   return 0;
}
