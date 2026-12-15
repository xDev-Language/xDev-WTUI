/*
 * $DOC$
 * $NAME$
 * GtIsResizeStep
 *
 * $ONELINER$
 * Check whether the window resizes by whole cells
 *
 * $SYNTAX$
 * xBool GtIsResizeStep( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the window resizes by whole cells, otherwise F.
 *
 * $DESCRIPTION$
 * Controls whether interactive window resizing snaps to whole text cells.
 *
 * $SEEALSO$
 * GtSetResizeStep
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Resize Step state: %s\n", GtIsResizeStep() ? "on" : "off" );

   return 0;
}
