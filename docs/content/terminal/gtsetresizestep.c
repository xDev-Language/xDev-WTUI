/*
 * $DOC$
 * $NAME$
 * GtSetResizeStep
 *
 * $ONELINER$
 * Choose whether resizing snaps to whole cells
 *
 * $SYNTAX$
 * void GtSetResizeStep( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls whether interactive window resizing snaps to whole text cells. Check the resulting state with GtIsResizeStep().
 *
 * $SEEALSO$
 * GtIsResizeStep
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsResizeStep();

   GtSetResizeStep( T );
   printf( "Resize Step state: %s\n", GtIsResizeStep() ? "on" : "off" );
   GtSetResizeStep( previous );

   return 0;
}
