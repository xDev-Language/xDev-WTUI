/*
 * $DOC$
 * $NAME$
 * GtGetViewMaxHeight
 *
 * $ONELINER$
 * Get the reported maximum number of text rows
 *
 * $SYNTAX$
 * int GtGetViewMaxHeight( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The driver’s reported row limit.
 *
 * $DESCRIPTION$
 * Some drivers report the current grid size as the view limit. Use GtGetDesktopRows() to estimate desktop capacity.
 *
 * $SEEALSO$
 * GtGetViewMaxWidth, GtGetViewportHeight
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Maximum view dimensions, row count (rows): %d\n", GtGetViewMaxHeight() );

   return 0;
}
