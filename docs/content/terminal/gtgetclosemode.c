/*
 * $DOC$
 * $NAME$
 * GtGetCloseMode
 *
 * $ONELINER$
 * Get the window close mode
 *
 * $SYNTAX$
 * int GtGetCloseMode( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The current close mode as a CLOSE_* constant.
 *
 * $DESCRIPTION$
 * Read the mode before temporarily changing how the window close button is handled. CLOSE_QUIT closes the application, CLOSE_KEY puts K_CLOSE in the input queue, which Inkey() returns with INKEY_GTEVENT in its mask, and CLOSE_DISABLED disables the close action.
 *
 * $SEEALSO$
 * GtSetCloseMode
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Close mode: %d\n", GtGetCloseMode() );

   return 0;
}
