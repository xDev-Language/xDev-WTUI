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
 * `fileName` - UTF-8 path to the text file, including its extension if present. A relative path is resolved from the current working directory.
 *
 * $RETURNS$
 * The file contents, or an empty string for `NULL`, an empty path, an empty file, or an open or read error. Copy the result if it needs to survive another `MemoRead()` call.
 *
 * $DESCRIPTION$
 * The entire file is loaded into memory, preserving its line endings and removing a final Ctrl+Z byte (0x1A). The first zero byte ends the visible C string. This is a text interface. Use `FOpen()` and `FRead()` for binary data.
 *
 * If an empty string needs to be distinguished from an open or read error, read with `FOpen()` and `FRead()` and check `FError()` immediately after those operations. The `MemoEdit()` example shows this approach and writes the edited string with `MemoWrit()` after the user accepts it.
 *
 * $SEEALSO$
 * MemoWrit, MemoEdit, MemoLine, FOpen, FRead, FError, Eol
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
