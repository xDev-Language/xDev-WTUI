/*
 * $DOC$
 * $NAME$
 * SetMode
 *
 * $ONELINER$
 * Change display mode to a specified number of rows and columns
 *
 * $SYNTAX$
 * xBool SetMode( int rows, int cols );
 *
 * $ARGUMENTS$
 * `rows` - Requested number of text rows. `NIL` keeps the current height.
 * `cols` - Requested number of text columns. `NIL` keeps the current width.
 *
 * $RETURNS$
 * T if the driver accepts the mode, otherwise F.
 *
 * $DESCRIPTION$
 * Request a different terminal grid size in rows and columns. Use `NIL` for a dimension that should stay at its current value. The active driver must accept the requested mode. After a successful call, use `MaxRow()` and `MaxCol()` to lay out the text screen with the resulting bounds.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   if( !SetMode( 25, 80 ) )
      return 1;

   DispOut( "25 rows, 80 columns", NULL );

   Inkey( 0, NIL );

   return 0;
}
