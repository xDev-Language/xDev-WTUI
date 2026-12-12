/*
 * $DOC$
 * $NAME$
 * GtIsFontSmooth
 *
 * $ONELINER$
 * Check whether font smoothing is enabled
 *
 * $SYNTAX$
 * xBool GtIsFontSmooth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if font smoothing is enabled, otherwise F.
 *
 * $DESCRIPTION$
 * Controls the font quality flag. The setter also asks the driver to rebuild the font at the current cell height.
 *
 * $SEEALSO$
 * GtSetFontSmooth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Font Smooth state: %s\n", GtIsFontSmooth() ? "on" : "off" );

   return 0;
}
