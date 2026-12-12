/*
 * $DOC$
 * $NAME$
 * GetClearB
 *
 * $ONELINER$
 * Get the character used for clearing
 *
 * $SYNTAX$
 * int GetClearB( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The Unicode code point set by `SetClearB()`, 0 to 0xFFFF. 32, a space, at the start.
 *
 * $DESCRIPTION$
 * Read the clearing character, usually to put it back after a temporary change.
 *
 * $SEEALSO$
 * SetClearB, GetClearA
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DispOutF( NULL, "Clearing character: U+%04X", ( unsigned int )GetClearB() );
   Inkey( 0, NIL );

   return 0;
}
