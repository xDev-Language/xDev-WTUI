/*
 * $DOC$
 * $NAME$
 * OutStd
 *
 * $ONELINER$
 * Write text to standard output
 *
 * $SYNTAX$
 * void OutStd( const char *text );
 *
 * $ARGUMENTS$
 * `text` - NUL-terminated text. NULL is treated as empty text.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Write text directly to the process's standard output stream and flush it. The call writes the supplied string as-is, so include line breaks in the text when needed. This is suitable for output that will be redirected or piped to another program and can be used without opening a terminal window.
 *
 * With `GtSetStdOutConsole( T )`, the text goes to the active terminal window instead. Use `OutStdF()` to format values for the same destination.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   OutStd( "Operation completed.\n" );

   return 0;
}
