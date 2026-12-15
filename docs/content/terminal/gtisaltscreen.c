/*
 * $DOC$
 * $NAME$
 * GtIsAltScreen
 *
 * $ONELINER$
 * Check whether the program draws on the alternate screen
 *
 * $SYNTAX$
 * xBool GtIsAltScreen( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the program draws on the alternate screen of the terminal, otherwise F; always F with drivers other than the terminal driver.
 *
 * $DESCRIPTION$
 * The alternate screen is set with GtSetAltScreen(). On the normal screen, the default, the output of the program stays in the terminal after it ends.
 *
 * $SEEALSO$
 * GtSetAltScreen
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Alternate screen: %s\n", GtIsAltScreen() ? "on" : "off" );

   return 0;
}
