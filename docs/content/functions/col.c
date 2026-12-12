/*
 * $DOC$
 * $NAME$
 * Col
 *
 * $ONELINER$
 * Return the screen cursor column position
 *
 * $SYNTAX$
 * int Col( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The current zero-based cursor column.
 *
 * $DESCRIPTION$
 * Read the zero-based column of the text cursor, which changes as output advances or `SetPos()` moves it. Use `Row()` with `Col()` to save a position before drawing elsewhere. `MaxCol()` gives the last visible column.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   SetPos( 2, 10 );
   printf( "Column: %d\n", Col() );

   return 0;
}
