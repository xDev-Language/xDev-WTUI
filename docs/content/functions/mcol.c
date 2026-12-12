/*
 * $DOC$
 * $NAME$
 * MCol
 *
 * $ONELINER$
 * Determine the mouse cursor's screen column position
 *
 * $SYNTAX$
 * int MCol( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The mouse column in text-cell coordinates, counted from zero.
 *
 * $DESCRIPTION$
 * Read the mouse pointer's current zero-based column in the terminal grid. Pair it with `MRow()` for hit testing after a mouse event. Use `MPresent()` to determine whether the driver offers mouse input. A region set by `MSetBounds()` holds the column inside it.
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

   printf( "Mouse column: %d\n", MCol() );

   return 0;
}
