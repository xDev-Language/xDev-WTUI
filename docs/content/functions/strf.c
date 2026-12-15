/*
 * $DOC$
 * $NAME$
 * StrF
 *
 * $ONELINER$
 * Format values into a string using printf conversions
 *
 * $SYNTAX$
 * const char *StrF( const char *format, ... ) XDEV_PRINTF( 1, 2 );
 *
 * $ARGUMENTS$
 * `format` - C `printf()` format string. Use `%%` for a literal percent sign. Pass `NULL` for an empty result.
 * `...`    - Values matching the types specified by the conversions in `format`.
 *
 * $RETURNS$
 * The formatted string, or an empty string if `format` is `NULL` or formatting fails. `StrF()` and `StrV()` share a result buffer. Copy the text if it needs to survive a later call to either function.
 *
 * $DESCRIPTION$
 * Format text for a label, message, or other string argument. Width, precision, and padding follow the C library's `printf()` rules. The declaration enables format checking on supported compilers.
 *
 * You can use the current result as a string argument to the next call, as in `StrF("[%s]", StrF("%03d", 7))`. Use `StrV()` when the arguments are already in a `va_list`.
 *
 * $OUTPUT$
 * [007] Total: 12.50
 *
 * $SEEALSO$
 * Str, OutStdF, DispOutF
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *label = StrF( "%03d", 7 );

   puts( StrF( "[%s] Total: %.2f", label, 12.5 ) );
   return 0;
}
