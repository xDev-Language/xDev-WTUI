/*
 * $DOC$
 * $NAME$
 * TransformC
 *
 * $ONELINER$
 * Format text using an xBase picture
 *
 * $SYNTAX$
 * const char *TransformC( const char *value, const char *picture );
 *
 * $ARGUMENTS$
 * `value`   - UTF-8 text to format. `NULL` is treated as an empty string.
 * `picture` - Formatting directives and optional character template. `NULL` gives the original text.
 *
 * $RETURNS$
 * The formatted text. The result remains valid until the next `TransformC()` call.
 *
 * $DESCRIPTION$
 * Use `@!` to uppercase the text or `@R` to insert literal template characters between the value characters. Separate the leading directives and the template with a space.
 *
 * `@D` and `@E` apply a template based on the configured date format. `@E` also exchanges the first two pairs of date characters.
 *
 * $SEEALSO$
 * DevOutPictC, TransformD, TransformL, TransformN, SetC
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( TransformC( "ab1234", "@!R XX-XXXX" ) );
   return 0;
}
