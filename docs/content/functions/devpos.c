/*
 * $DOC$
 * $NAME$
 * DevPos
 *
 * $ONELINER$
 * Move the text window cursor
 *
 * $SYNTAX$
 * void DevPos( int row, int col );
 *
 * $ARGUMENTS$
 * `row` - Zero-based screen row. Negative values are treated as zero.
 * `col` - Zero-based screen column. Negative values are treated as zero.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Move the text cursor before drawing a field or label with `DevOut()`. This C implementation uses `SetPos()` and updates the position reported by `Row()` and `Col()`.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   DevPos( 2, 5 );
   DevOut( "Invoice total", NULL );

   Inkey( 0, NIL );

   return 0;
}
