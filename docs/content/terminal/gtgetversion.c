/*
 * $DOC$
 * $NAME$
 * GtGetVersion
 *
 * $ONELINER$
 * Get the terminal driver name
 *
 * $SYNTAX$
 * const char *GtGetVersion( xBool full );
 *
 * $ARGUMENTS$
 * `full` - selects the full driver name with `T` or the short identifier with `F`.
 *
 * $RETURNS$
 * The driver name as a library-owned string.
 *
 * $DESCRIPTION$
 * Use the short identifier for diagnostics. A subsequent call replaces the returned buffer.
 *
 * $SEEALSO$
 * GtGetRendererName
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Driver: %s\n", GtGetVersion( F ) );

   return 0;
}
