/*
 * $DOC$
 * $NAME$
 * GtGetFontWidth
 *
 * $ONELINER$
 * Get the width of one text cell
 *
 * $SYNTAX$
 * int GtGetFontWidth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The cell width in pixels.
 *
 * $DESCRIPTION$
 * Use it with GtGetFontSize() when converting a grid of cells into pixel dimensions.
 *
 * $SEEALSO$
 * GtGetFontSize, GtGetLogicalWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Text cell dimensions, width (pixels): %d\n", GtGetFontWidth() );

   return 0;
}
