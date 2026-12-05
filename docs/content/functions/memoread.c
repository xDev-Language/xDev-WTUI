/*
 * $DOC$
 * $NAME$
 * MemoRead
 *
 * $ONELINER$
 * Load a text file into a string
 *
 * $SYNTAX$
 * const char *MemoRead( const char *fileName );
 *
 * $ARGUMENTS$
 * `fileName` - Path to the text file.
 *
 * $RETURNS$
 * The file contents, or an empty string if the file cannot be opened or read. The result remains valid until the next `MemoRead()` call.
 *
 * $DESCRIPTION$
 * A final Ctrl+Z byte is removed. An embedded zero byte ends the visible C string. To read binary data, use `FOpen()` and `FRead()`.
 *
 * $SEEALSO$
 * MemoWrit, MemoEdit, FOpen, FRead, Eol
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *text = MemoRead( "README.md" );

   printf( "%.60s\n", text );
   return 0;
}
