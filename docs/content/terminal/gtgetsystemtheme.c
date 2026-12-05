/*
 * $DOC$
 * $NAME$
 * GtGetSystemTheme
 *
 * $ONELINER$
 * Get the system color theme
 *
 * $SYNTAX$
 * const char *GtGetSystemTheme( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * LIGHT, DARK, or UNKNOWN as reported by the active driver.
 *
 * $DESCRIPTION$
 * This is the system theme hint. Use SetColor() to apply the application’s own palette. The library replaces the returned string on the next call.
 *
 * $SEEALSO$
 * SetColor
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "System theme: %s\n", GtGetSystemTheme() );

   return 0;
}
