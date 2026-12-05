/*
 * $DOC$
 * $NAME$
 * QOutV
 *
 * $ONELINER$
 * Start a new line in the text window and write formatted text from a va_list
 *
 * $SYNTAX$
 * void QOutV( const char *format, va_list args );
 *
 * $ARGUMENTS$
 * `format` - printf-style format. NULL is treated as empty text.
 * `args`   - Values for the conversions in `format`, started with va_start() by the caller.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Format an existing `va_list` and write the result through `QOut()`, with a new line before the text. This form is useful when forwarding arguments from a variadic terminal output helper. Use `va_copy()` if you need to reuse the argument list after the call.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

// The own function passes its values on
static void Report( const char *format, ... )
{
   va_list args;

   va_start( args, format );
   QOutV( format, args );
   va_end( args );
}

int main( void )
{
   Report( "%s: %d", "Errors", 0 );

   Inkey( 0, NIL );

   return 0;
}
