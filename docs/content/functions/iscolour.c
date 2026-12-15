/*
 * $DOC$
 * $NAME$
 * IsColour
 *
 * $ONELINER$
 * Determine if the current computer has color capability
 *
 * $SYNTAX$
 * xBool IsColour( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the driver reports color support, otherwise F.
 *
 * $DESCRIPTION$
 * This spelling of `IsColor()` queries the same active text driver. It lets applications choose display attributes for a color-capable or monochrome terminal.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DispOut( "Status", IsColour() ? "GR+/B" : NULL );

   Inkey( 0, NIL );

   return 0;
}
