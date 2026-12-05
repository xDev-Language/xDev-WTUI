/*
 * $DOC$
 * $NAME$
 * MSetPos
 *
 * $ONELINER$
 * Set a new position for the mouse cursor
 *
 * $SYNTAX$
 * void MSetPos( int row, int col );
 *
 * $ARGUMENTS$
 * `row` - Destination row in zero-based text-cell coordinates.
 * `col` - Destination column in zero-based text-cell coordinates.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Ask the active driver to move the mouse pointer to a zero-based screen cell. Use `MRow()` and `MCol()` to read the resulting position, or `MSetCursor()` to change pointer visibility. A region set by `MSetBounds()` holds the position: a cell outside it moves the pointer to the nearest edge of the region.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   if( !MPresent() )
   {
      puts( "Mouse unavailable." );
      return 0;
   }

   MSetPos( 5, 10 );
   printf( "Mouse position: %d, %d\n", MRow(), MCol() );

   return 0;
}
