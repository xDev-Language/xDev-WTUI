/*
 * $DOC$
 * $NAME$
 * GtGetDesktopDepth
 *
 * $ONELINER$
 * Get the desktop color depth
 *
 * $SYNTAX$
 * int GtGetDesktopDepth( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The desktop color depth in bits per pixel.
 *
 * $DESCRIPTION$
 * Use this for desktop diagnostics. The terminal render target can use its own color depth, reported by GtGetScreenDepth().
 *
 * $SEEALSO$
 * GtGetScreenDepth, GtGetDesktopWidth
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Desktop depth (bits per pixel): %d\n", GtGetDesktopDepth() );

   return 0;
}
