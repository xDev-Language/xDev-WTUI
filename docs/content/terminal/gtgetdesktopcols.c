/*
 * $DOC$
 * $NAME$
 * GtGetDesktopCols
 *
 * $ONELINER$
 * Get the number of text columns that fit on the desktop
 *
 * $SYNTAX$
 * int GtGetDesktopCols( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The desktop capacity in text columns.
 *
 * $DESCRIPTION$
 * The driver measures the desktop in units of the current text cell width. Use GtGetDesktopRows() for the row capacity.
 *
 * $SEEALSO$
 * GtGetDesktopRows, GtGetDesktopWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Desktop capacity, column count (columns): %d\n", GtGetDesktopCols() );

   return 0;
}
