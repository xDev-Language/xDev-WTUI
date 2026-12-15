/*
 * $DOC$
 * $NAME$
 * StrV
 *
 * $ONELINER$
 * Format a string from a list of arguments
 *
 * $SYNTAX$
 * const char *StrV( const char *format, va_list args );
 *
 * $ARGUMENTS$
 * `format` - Format as in `printf()`.
 * `args`   - The arguments of the format, started with `va_start()`.
 *
 * $RETURNS$
 * The formatted text. An empty string when `format` is `NULL` or cannot be formatted. The result remains valid until the next `StrV()` or `StrF()` call.
 *
 * $DESCRIPTION$
 * The form of `StrF()` for a function that takes a format and a variable number of arguments itself and passes them on. `StrF()` and `StrV()` keep the result in one buffer, and the old result may be an argument of the next call.
 *
 * $SEEALSO$
 * StrF, Str
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdarg.h>
#include <stdio.h>

static void status( const char *format, ... )
{
   va_list args;

   va_start( args, format );
   printf( "[%s]\n", StrV( format, args ) );
   va_end( args );
}

int main( void )
{
   status( "%d of %d files", 3, 12 );
   return 0;
}
