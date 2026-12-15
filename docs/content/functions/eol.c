/*
 * $DOC$
 * $NAME$
 * Eol
 *
 * $ONELINER$
 * Detect the line ending used in a string
 *
 * $SYNTAX$
 * const char *Eol( const char *text );
 *
 * $ARGUMENTS$
 * `text` - Text to inspect. With `NULL` or no line breaks, the platform default is used.
 *
 * $RETURNS$
 * A constant string containing CRLF, LF, or CR.
 *
 * $DESCRIPTION$
 * CRLF takes precedence when present anywhere in the input, followed by LF and then CR. Soft returns written by `MemoEdit()` are not counted as line endings. Text with no line endings uses CRLF on Windows and LF on other platforms. `MemoEdit()` uses this choice for hard line breaks.
 *
 * $SEEALSO$
 * ATokens, MemoEdit, MemoRead
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>
#include <string.h>

int main( void )
{
   const char *end = Eol( "First\r\nSecond" );

   printf( "%s\n", strcmp( end, "\r\n" ) == 0 ? "CRLF" : "Other" );
   return 0;
}
