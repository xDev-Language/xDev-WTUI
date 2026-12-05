/*
 * $DOC$
 * $NAME$
 * GtIsFontNoStretch
 *
 * $ONELINER$
 * Check whether narrow glyphs keep their width
 *
 * $SYNTAX$
 * xBool GtIsFontNoStretch( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if narrow glyphs keep their width, otherwise F.
 *
 * $DESCRIPTION$
 * Controls whether the driver preserves a narrow glyph’s width inside a cell.
 *
 * $SEEALSO$
 * GtSetFontNoStretch
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Font No Stretch state: %s\n", GtIsFontNoStretch() ? "on" : "off" );

   return 0;
}
