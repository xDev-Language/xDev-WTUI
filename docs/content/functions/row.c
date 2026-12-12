/*
 * $DOC$
 * $NAME$
 * Row
 *
 * $ONELINER$
 * Return the screen row position of the cursor
 *
 * $SYNTAX$
 * int Row( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The current zero-based cursor row.
 *
 * $DESCRIPTION$
 * Read the zero-based row of the text cursor. Both console output and `SetPos()` can change it. Save `Row()` and `Col()` before temporary output and pass them to `SetPos()` to restore the position.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   SetPos( 2, 10 );
   printf( "Row: %d\n", Row() );

   return 0;
}
