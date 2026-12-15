/*
 * $DOC$
 * $NAME$
 * GtGetFontName
 *
 * $ONELINER$
 * Get the active font name
 *
 * $SYNTAX$
 * const char *GtGetFontName( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The font name supplied by the active driver.
 *
 * $DESCRIPTION$
 * The library owns the returned string and replaces it on the next call. Drivers with built-in fonts may report a fixed name.
 *
 * $SEEALSO$
 * GtSetFont, GtGetFontSize
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Font: %s\n", GtGetFontName() );

   return 0;
}
