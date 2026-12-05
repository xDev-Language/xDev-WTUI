/*
 * $DOC$
 * $NAME$
 * GtIsResizeFont
 *
 * $ONELINER$
 * Check whether resizing changes the font size
 *
 * $SYNTAX$
 * xBool GtIsResizeFont( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if resizing changes the font size, otherwise F.
 *
 * $DESCRIPTION$
 * Controls whether the driver resizes the font while preserving the number of rows and columns.
 *
 * $SEEALSO$
 * GtSetResizeFont
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Resize Font state: %s\n", GtIsResizeFont() ? "on" : "off" );

   return 0;
}
