/*
 * $DOC$
 * $NAME$
 * GtIsFontClearBackground
 *
 * $ONELINER$
 * Check whether text drawing clears the cell background
 *
 * $SYNTAX$
 * xBool GtIsFontClearBackground( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if text drawing clears the cell background, otherwise F.
 *
 * $DESCRIPTION$
 * Controls whether each cell background is cleared before the glyph is drawn.
 *
 * $SEEALSO$
 * GtSetFontClearBackground
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Font Clear Background state: %s\n", GtIsFontClearBackground() ? "on" : "off" );

   return 0;
}
