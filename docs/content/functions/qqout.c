/*
 * $DOC$
 * $NAME$
 * QQOut
 *
 * $ONELINER$
 * Write text to the current line in the text window
 *
 * $SYNTAX$
 * void QQOut( const char *text );
 *
 * $ARGUMENTS$
 * `text` - NUL-terminated text. NULL is treated as empty text.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Write a string using terminal console output without inserting a line break before it. This lets several calls build one line. Line breaks in the supplied text still take effect, and console output wraps at the right edge and scrolls at the bottom. Use `QOut()` to start a new line.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   QQOut( "Invoice: " );
   QQOut( "125.00" );

   Inkey( 0, NIL );

   return 0;
}
