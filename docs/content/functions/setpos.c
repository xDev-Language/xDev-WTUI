/*
 * $DOC$
 * $NAME$
 * SetPos
 *
 * $ONELINER$
 * Move the cursor to a new position
 *
 * $SYNTAX$
 * void SetPos( int row, int col );
 *
 * $ARGUMENTS$
 * `row` - Zero-based screen row. Negative values are treated as zero.
 * `col` - Zero-based screen column. Negative values are treated as zero.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Move the zero-based text cursor to the cell where subsequent `DispOut()` or `DevOut()` output should start. `Row()` and `Col()` report the new position. Negative coordinates are treated as zero. Use `SetCursor()` to change its appearance or visibility.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   SetPos( 2, 5 );
   DispOut( "Row 2, column 5", NULL );

   Inkey( 0, NIL );

   return 0;
}
