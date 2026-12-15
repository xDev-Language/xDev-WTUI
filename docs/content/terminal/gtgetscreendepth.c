/*
 * $DOC$
 * $NAME$
 * GtGetScreenDepth
 *
 * $ONELINER$
 * Get the terminal color depth
 *
 * $SYNTAX$
 * int GtGetScreenDepth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The terminal color depth in bits per pixel.
 *
 * $DESCRIPTION$
 * Use this to report the color depth of the active screen renderer. Use GtGetDesktopDepth() to query the desktop.
 *
 * $SEEALSO$
 * GtGetDesktopDepth, GtGetRendererName
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Terminal depth (bits per pixel): %d\n", GtGetScreenDepth() );

   return 0;
}
