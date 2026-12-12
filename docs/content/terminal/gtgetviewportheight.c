/*
 * $DOC$
 * $NAME$
 * GtGetViewportHeight
 *
 * $ONELINER$
 * Get the current viewport height in text rows
 *
 * $SYNTAX$
 * int GtGetViewportHeight( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The number of text rows in the current viewport.
 *
 * $DESCRIPTION$
 * Use GtGetViewportWidth() for the column count. The two values describe the text grid.
 *
 * $SEEALSO$
 * GtGetViewportWidth, GtGetViewMaxHeight
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Viewport dimensions, row count (rows): %d\n", GtGetViewportHeight() );

   return 0;
}
