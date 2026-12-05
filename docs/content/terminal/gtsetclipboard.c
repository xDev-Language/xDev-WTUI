/*
 * $DOC$
 * $NAME$
 * GtSetClipboard
 *
 * $ONELINER$
 * Write text to the clipboard
 *
 * $SYNTAX$
 * void GtSetClipboard( const char *text );
 *
 * $ARGUMENTS$
 * `text` - is the UTF-8 text to copy. Use `NULL` for an empty string.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Replaces the current clipboard text on drivers that support clipboard access. Use GtGetClipboard() to read back the text.
 *
 * $SEEALSO$
 * GtGetClipboard, GtPasteClipboard
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   GtSetClipboard( "Sample text" );
   puts( GtGetClipboard() );

   return 0;
}
