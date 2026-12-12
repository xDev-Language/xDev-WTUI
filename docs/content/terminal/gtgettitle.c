/*
 * $DOC$
 * $NAME$
 * GtGetTitle
 *
 * $ONELINER$
 * Read the window title
 *
 * $SYNTAX$
 * const char *GtGetTitle( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The current title string reported by the driver.
 *
 * $DESCRIPTION$
 * The library replaces the returned text on the next call. Copy the text if it must remain available.
 *
 * $SEEALSO$
 * GtSetTitle
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Window title: %s\n", GtGetTitle() );

   return 0;
}
