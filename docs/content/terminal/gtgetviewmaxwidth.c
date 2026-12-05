/*
 * $DOC$
 * $NAME$
 * GtGetViewMaxWidth
 *
 * $ONELINER$
 * Get the reported maximum number of text columns
 *
 * $SYNTAX$
 * int GtGetViewMaxWidth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The driver’s reported column limit.
 *
 * $DESCRIPTION$
 * Some drivers report the current grid size as the view limit. Use GtGetDesktopCols() to estimate desktop capacity.
 *
 * $SEEALSO$
 * GtGetViewMaxHeight, GtGetViewportWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Maximum view dimensions, column count (columns): %d\n", GtGetViewMaxWidth() );

   return 0;
}
