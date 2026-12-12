/*
 * $DOC$
 * $NAME$
 * TransformD
 *
 * $ONELINER$
 * Format a date using the configured date format
 *
 * $SYNTAX$
 * const char *TransformD( int value, const char *picture );
 *
 * $ARGUMENTS$
 * `value`   - Date value, for example one returned by `Date()` or `CToD()`.
 * `picture` - Picture directives for the date. `NULL` uses the ordinary date format.
 *
 * $RETURNS$
 * The formatted date text. The result remains valid until the next `TransformD()` call.
 *
 * $DESCRIPTION$
 * The date layout comes from `_SET_DATEFORMAT`. Use `@E` to exchange the day and month layout and `@S<n>` to limit the result to `n` characters.
 *
 * $SEEALSO$
 * DevOutPictD, Date, CToD, DToC, SetC
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( TransformD( Date(), NULL ) );
   return 0;
}
