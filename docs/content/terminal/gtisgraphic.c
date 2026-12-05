/*
 * $DOC$
 * $NAME$
 * GtIsGraphic
 *
 * $ONELINER$
 * Check whether the terminal has graphics capability
 *
 * $SYNTAX$
 * xBool GtIsGraphic( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the terminal has graphics capability, otherwise F.
 *
 * $DESCRIPTION$
 * Use the driver’s graphics capability flag before choosing a UI that needs pixel drawing.
 *
 * $SEEALSO$
 * GDrawMode, GLine
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Graphic state: %s\n", GtIsGraphic() ? "on" : "off" );

   return 0;
}
