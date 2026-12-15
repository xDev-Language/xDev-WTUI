/*
 * $DOC$
 * $NAME$
 * MemoWrit
 *
 * $ONELINER$
 * Write a string to a text file
 *
 * $SYNTAX$
 * xBool       MemoWrit( const char *fileName, const char *text );
 *
 * $ARGUMENTS$
 * `fileName` - UTF-8 path to create or overwrite, including the desired extension. A relative path is resolved from the current working directory.
 * `text`     - Text to write. `NULL` writes an empty file.
 *
 * $RETURNS$
 * `T` when the entire string is written and the file closes successfully. `F` for `NULL`, an empty path, or an open, write, or close error.
 *
 * $DESCRIPTION$
 * An existing file is truncated when it is opened for writing. The supplied bytes are written as-is up to the first zero byte. The function leaves line endings as supplied and adds no Ctrl+Z byte.
 *
 * Use `MemoWrit()` to export memo text or store the result of `MemoEdit()`. To turn the editor's soft line endings into hard line breaks before exporting, pass the string through `HardCR()`.
 *
 * $SEEALSO$
 * MemoRead, MemoEdit, MemoTran, HardCR, Eol, File
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *fileName = "memo-example.txt";

   if( File( fileName ) || !MemoWrit( fileName, "First\nSecond\n" ) )
      return 1;

   fputs( MemoRead( fileName ), stdout );
   return 0;
}
