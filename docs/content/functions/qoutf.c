/*
 * $DOC$
 * $NAME$
 * QOutF
 *
 * $ONELINER$
 * Start a new line in the text window and write formatted text
 *
 * $SYNTAX$
 * void QOutF( const char *format, ... );
 *
 * $ARGUMENTS$
 * `format` - printf-style format. NULL is treated as empty text.
 * `...`    - Values for the conversions in `format`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Format values with `printf()` conversions and send the resulting text to `QOut()`, which starts a new terminal line. An empty result still advances to a new line. The declaration enables format checking on supported compilers. Use `QQOutF()` to continue the existing line.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   QOutF( "Row %d, column %d", Row(), Col() );

   Inkey( 0, NIL );

   return 0;
}
