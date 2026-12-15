/*
 * $DOC$
 * $NAME$
 * IsColor
 *
 * $ONELINER$
 * Determine if the current computer has color capability
 *
 * $SYNTAX$
 * xBool IsColor( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the driver reports color support, otherwise F.
 *
 * $DESCRIPTION$
 * Ask the active text driver whether it reports color support. Use the result when choosing between color pairs and readable monochrome attributes for the same interface. `IsColour()` is the same query.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DispOut( "Status", IsColor() ? "GR+/B" : NULL );

   Inkey( 0, NIL );

   return 0;
}
