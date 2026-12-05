/*
 * $DOC$
 * $NAME$
 * GtSetTitle
 *
 * $ONELINER$
 * Set the window title
 *
 * $SYNTAX$
 * void GtSetTitle( const char *title );
 *
 * $ARGUMENTS$
 * `title` - is the UTF-8 window title. Pass `NULL` for an empty title.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Sets the title shown by the window manager. Use GtGetTitle() to query the title reported by the driver.
 *
 * $SEEALSO$
 * GtGetTitle
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   GtSetTitle( "Inventory" );
   puts( GtGetTitle() );

   return 0;
}
