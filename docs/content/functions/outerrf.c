/*
 * $DOC$
 * $NAME$
 * OutErrF
 *
 * $ONELINER$
 * Write formatted text to standard error
 *
 * $SYNTAX$
 * void OutErrF( const char *format, ... );
 *
 * $ARGUMENTS$
 * `format` - printf-style format. NULL is treated as empty text.
 * `...`    - Values for the conversions in `format`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Format a diagnostic with `printf()` conversions and send it through `OutErr()`. `GtSetStdErrConsole( T )` directs the output to the terminal window. Add `\n` to the format when it should end a line. The declaration enables format checking on supported compilers.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   OutErrF( "Cannot open %s.\n", "customers.dbf" );

   return 1;
}
