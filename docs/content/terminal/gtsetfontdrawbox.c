/*
 * $DOC$
 * $NAME$
 * GtSetFontDrawBox
 *
 * $ONELINER$
 * Choose how box characters are drawn
 *
 * $SYNTAX$
 * void GtSetFontDrawBox( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls drawing box characters from line primitives instead of the font glyphs on drivers that implement the option. Check the resulting state with GtIsFontDrawBox().
 *
 * $SEEALSO$
 * GtIsFontDrawBox
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsFontDrawBox();

   GtSetFontDrawBox( T );
   printf( "Font Draw Box state: %s\n", GtIsFontDrawBox() ? "on" : "off" );
   GtSetFontDrawBox( previous );

   return 0;
}
