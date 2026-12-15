/*
 * $DOC$
 * $NAME$
 * GtGetViewportWidth
 *
 * $ONELINER$
 * Get the current viewport width in text columns
 *
 * $SYNTAX$
 * int GtGetViewportWidth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The number of text columns in the current viewport.
 *
 * $DESCRIPTION$
 * Use GtGetViewportHeight() for the row count. The two values describe the text grid.
 *
 * $SEEALSO$
 * GtGetViewportHeight, GtGetViewMaxWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Viewport dimensions, column count (columns): %d\n", GtGetViewportWidth() );

   return 0;
}
