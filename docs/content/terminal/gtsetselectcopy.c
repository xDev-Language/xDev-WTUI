/*
 * $DOC$
 * $NAME$
 * GtSetSelectCopy
 *
 * $ONELINER$
 * Control copying text selected with the mouse
 *
 * $SYNTAX$
 * void GtSetSelectCopy( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls automatic copying of text selected with the mouse to the clipboard. Check the resulting state with GtIsSelectCopy().
 *
 * $SEEALSO$
 * GtIsSelectCopy
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsSelectCopy();

   GtSetSelectCopy( T );
   printf( "Select Copy state: %s\n", GtIsSelectCopy() ? "on" : "off" );
   GtSetSelectCopy( previous );

   return 0;
}
