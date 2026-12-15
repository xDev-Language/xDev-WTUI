/*
 * $DOC$
 * $NAME$
 * GtGetRendererName
 *
 * $ONELINER$
 * Get the renderer name
 *
 * $SYNTAX$
 * const char *GtGetRendererName( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * A driver-reported renderer string, such as WVT/GDI.
 *
 * $DESCRIPTION$
 * Use it in diagnostics for the currently selected driver. The library replaces the returned buffer on the next call.
 *
 * $SEEALSO$
 * GtGetVersion
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Renderer: %s\n", GtGetRendererName() );

   return 0;
}
