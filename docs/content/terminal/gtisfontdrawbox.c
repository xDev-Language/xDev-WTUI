/*
 * $DOC$
 * $NAME$
 * GtIsFontDrawBox
 *
 * $ONELINER$
 * Check whether the driver draws box characters
 *
 * $SYNTAX$
 * xBool GtIsFontDrawBox( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the driver draws box characters, otherwise F.
 *
 * $DESCRIPTION$
 * Controls drawing box characters from line primitives instead of the font glyphs on drivers that implement the option.
 *
 * $SEEALSO$
 * GtSetFontDrawBox
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Font Draw Box state: %s\n", GtIsFontDrawBox() ? "on" : "off" );

   return 0;
}
