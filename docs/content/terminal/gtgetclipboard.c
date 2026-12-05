/*
 * $DOC$
 * $NAME$
 * GtGetClipboard
 *
 * $ONELINER$
 * Read clipboard text
 *
 * $SYNTAX$
 * const char *GtGetClipboard( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * UTF-8 text from the clipboard, or an empty string when the driver supplies no text.
 *
 * $DESCRIPTION$
 * Copy the returned text before reading this function again if you need to keep it. The library owns the returned buffer.
 *
 * $SEEALSO$
 * GtSetClipboard, GtPasteClipboard
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Clipboard: %s\n", GtGetClipboard() );

   return 0;
}
