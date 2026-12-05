/*
 * $DOC$
 * $NAME$
 * OutStdF
 *
 * $ONELINER$
 * Write formatted text to standard output
 *
 * $SYNTAX$
 * void OutStdF( const char *format, ... );
 *
 * $ARGUMENTS$
 * `format` - printf-style format. NULL is treated as empty text.
 * `...`    - Values for the conversions in `format`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Format values with `printf()` conversions and write through `OutStd()`. The text follows the current standard output destination. Include `\n` in the format to end a line. The declaration enables format checking on supported compilers.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   OutStdF( "%d records copied.\n", 42 );

   return 0;
}
