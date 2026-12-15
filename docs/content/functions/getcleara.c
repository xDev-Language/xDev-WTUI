/*
 * $DOC$
 * $NAME$
 * GetClearA
 *
 * $ONELINER$
 * Get the color used for clearing
 *
 * $SYNTAX$
 * int GetClearA( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The color number set by `SetClearA()`, 0 to 255. 7, W/N, at the start.
 *
 * $DESCRIPTION$
 * Read the clearing color, usually to put it back after a temporary change.
 *
 * $SEEALSO$
 * SetClearA, GetClearB, NToColor
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DispOutF( NULL, "Clearing color: %d (%s)", GetClearA(), NToColor( GetClearA(), T ) );
   Inkey( 0, NIL );

   return 0;
}
