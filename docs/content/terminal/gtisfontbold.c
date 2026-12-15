/*
 * $DOC$
 * $NAME$
 * GtIsFontBold
 *
 * $ONELINER$
 * Check whether the font is bold
 *
 * $SYNTAX$
 * xBool GtIsFontBold( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the font is bold, otherwise F.
 *
 * $DESCRIPTION$
 * Controls the active font weight. The setter also asks the driver to rebuild the font at the current cell height.
 *
 * $SEEALSO$
 * GtSetFontBold
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Font Bold state: %s\n", GtIsFontBold() ? "on" : "off" );

   return 0;
}
