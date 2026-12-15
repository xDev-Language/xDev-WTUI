/*
 * $DOC$
 * $NAME$
 * QQOutF
 *
 * $ONELINER$
 * Write formatted text to the current line in the text window
 *
 * $SYNTAX$
 * void QQOutF( const char *format, ... );
 *
 * $ARGUMENTS$
 * `format` - printf-style format. NULL is treated as empty text.
 * `...`    - Values for the conversions in `format`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Format values with `printf()` conversions and send the result to `QQOut()`. The output starts at the current terminal cursor without a leading line break. The declaration enables format checking on supported compilers. Use `QOutF()` to start a new line before the formatted text.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   QQOutF( "%d of %d files", 3, 10 );

   Inkey( 0, NIL );

   return 0;
}
