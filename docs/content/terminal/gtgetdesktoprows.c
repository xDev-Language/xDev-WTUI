/*
 * $DOC$
 * $NAME$
 * GtGetDesktopRows
 *
 * $ONELINER$
 * Get the number of text rows that fit on the desktop
 *
 * $SYNTAX$
 * int GtGetDesktopRows( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The desktop capacity in text rows.
 *
 * $DESCRIPTION$
 * The driver measures the desktop in units of the current text cell height. Use GtGetDesktopCols() for the column capacity.
 *
 * $SEEALSO$
 * GtGetDesktopCols, GtGetDesktopHeight
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Desktop capacity, row count (rows): %d\n", GtGetDesktopRows() );

   return 0;
}
