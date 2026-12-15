/*
 * $DOC$
 * $NAME$
 * QQOutV
 *
 * $ONELINER$
 * Write formatted text from a va_list to the current line in the text window
 *
 * $SYNTAX$
 * void QQOutV( const char *format, va_list args );
 *
 * $ARGUMENTS$
 * `format` - printf-style format. NULL is treated as empty text.
 * `args`   - Values for the conversions in `format`, started with va_start() by the caller.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Format an existing `va_list` for `QQOut()`. Use it in a variadic output helper that continues on the current terminal line. Line breaks can still come from the formatted text. Use `va_copy()` if you need to reuse the argument list after the call.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

// The own function passes its values on
static void Append( const char *format, ... )
{
   va_list args;

   va_start( args, format );
   QQOutV( format, args );
   va_end( args );
}

int main( void )
{
   Append( "%d%%", 75 );

   Inkey( 0, NIL );

   return 0;
}
