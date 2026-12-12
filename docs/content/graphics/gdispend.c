/*
 * $DOC$
 * $NAME$
 * GDispEnd
 *
 * $ONELINER$
 * Show the collected pixel drawing
 *
 * $SYNTAX$
 * void GDispEnd( void );
 *
 * $ARGUMENTS$
 * None.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Ends the GDispBegin() started last. When the outermost GDispBegin() ends, the window shows everything drawn since it.
 *
 * $SEEALSO$
 * GDispBegin, DispEnd
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   GDispBegin();
   GRect( 20, 20, 120, 220, GMakeColor( 255, 255, 255 ), F );
   GLine( 20, 20, 120, 220, GMakeColor( 255, 0, 0 ) );
   GDispEnd();

   Inkey( 0, NIL );

   return 0;
}
