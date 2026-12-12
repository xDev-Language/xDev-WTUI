/*
 * $DOC$
 * $NAME$
 * TransformL
 *
 * $ONELINER$
 * Format a logical value as text
 *
 * $SYNTAX$
 * const char *TransformL( xBool value, const char *picture );
 *
 * $ARGUMENTS$
 * `value`   - Logical value `T` or `F`.
 * `picture` - Optional logical template. Use `Y` to render the value as `Y` or `N`. With `NULL`, the result is `T` or `F`.
 *
 * $RETURNS$
 * The formatted logical text. The result remains valid until the next `TransformL()` call.
 *
 * $DESCRIPTION$
 * Use a `Y` template for yes or no output. The logical picture also supports literal template characters with `@R`.
 *
 * $SEEALSO$
 * DevOutPictL, TransformC, TransformD, TransformN
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   puts( TransformL( T, "Y" ) );
   puts( TransformL( F, "Y" ) );
   return 0;
}
