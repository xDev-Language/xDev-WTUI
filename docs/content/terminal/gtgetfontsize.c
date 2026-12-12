/*
 * $DOC$
 * $NAME$
 * GtGetFontSize
 *
 * $ONELINER$
 * Get the height of one text cell
 *
 * $SYNTAX$
 * int GtGetFontSize( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The cell height in pixels.
 *
 * $DESCRIPTION$
 * This is a terminal cell height. GtGetFontWidth() reports the corresponding width.
 *
 * $SEEALSO$
 * GtGetFontWidth, GtGetLogicalHeight
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Text cell dimensions, height (pixels): %d\n", GtGetFontSize() );

   return 0;
}
