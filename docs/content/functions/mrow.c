/*
 * $DOC$
 * $NAME$
 * MRow
 *
 * $ONELINER$
 * Determine a mouse cursor's screen row position
 *
 * $SYNTAX$
 * int MRow( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The mouse row in text-cell coordinates, counted from zero.
 *
 * $DESCRIPTION$
 * Read the mouse pointer's current zero-based row in the terminal grid. Pair it with `MCol()` to locate the mouse over a displayed control. Use `MPresent()` to check for mouse support. A region set by `MSetBounds()` holds the row inside it.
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

   printf( "Mouse row: %d\n", MRow() );

   return 0;
}
