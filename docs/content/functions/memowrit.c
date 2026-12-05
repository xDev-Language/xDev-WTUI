/*
 * $DOC$
 * $NAME$
 * MemoWrit
 *
 * $ONELINER$
 * Write a string to a text file
 *
 * $SYNTAX$
 * xBool MemoWrit( const char *fileName, const char *text );
 *
 * $ARGUMENTS$
 * `fileName` - Path to create or overwrite.
 * `text`     - Text to write. `NULL` writes an empty file.
 *
 * $RETURNS$
 * `T` when the entire string is written and the file closes successfully, otherwise `F`.
 *
 * $DESCRIPTION$
 * The supplied bytes are written without line-ending conversion or an added Ctrl+Z byte. The output ends at the first zero byte in the C string.
 *
 * $SEEALSO$
 * MemoRead, MemoEdit, Eol, File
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
