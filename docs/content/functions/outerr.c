/*
 * $DOC$
 * $NAME$
 * OutErr
 *
 * $ONELINER$
 * Write text to standard error
 *
 * $SYNTAX$
 * void OutErr( const char *text );
 *
 * $ARGUMENTS$
 * `text` - NUL-terminated text. NULL is treated as empty text.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Write diagnostic text to the process's standard error stream and flush it. Each call writes the supplied string as-is. Include a newline when the diagnostic should end a line. Nonempty output can be sent to a file or pipe using the process's standard error redirection.
 *
 * With `GtSetStdErrConsole( T )`, the text goes to the active terminal window instead. Plain stream output does not open a window. Use `OutErrF()` to format a diagnostic.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   OutErr( "Could not open the input file.\n" );

   return 0;
}
