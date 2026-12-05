/*
 * $DOC$
 * $NAME$
 * MaxRow
 *
 * $ONELINER$
 * Determine the maximum visible screen row
 *
 * $SYNTAX$
 * int MaxRow( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The last visible zero-based row index.
 *
 * $DESCRIPTION$
 * Use the zero-based bottom edge to place a status line or bound a text rectangle. `MaxRow() + 1` is the current height in rows. Read it again after a resize or `SetMode()` when laying out the screen.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Screen height: %d rows\n", MaxRow() + 1 );

   return 0;
}
