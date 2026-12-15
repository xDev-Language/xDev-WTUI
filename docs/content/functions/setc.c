/*
 * $DOC$
 * $NAME$
 * SetC
 *
 * $ONELINER$
 * Inspect or change a character system setting
 *
 * $SYNTAX$
 * const char *SetC( int specifier, const char *value );
 *
 * $ARGUMENTS$
 * `specifier` - _SET_COLOR or _SET_DATEFORMAT, from xdev-set.h.
 * `value`     - New string value, or NULL to read the current setting.
 *
 * $RETURNS$
 * A pointer to the previous setting string, or NULL for an unsupported specifier.
 *
 * $DESCRIPTION$
 * Use this string-setting interface for `_SET_DATEFORMAT` and `_SET_COLOR`. `_SET_DATEFORMAT` sets the day, month and year order used by `CToD()` and the display format used by `DToC()`. For example, `"dd/mm/yyyy"` displays a four-digit year. `_SET_COLOR` delegates to `SetColor()`.
 *
 * Passing `NULL` reads the current value without changing it. The returned text stays valid until the same setting is changed again, so the previous value returned by a change can be passed back later to restore it, even when `DToC()`, `CToD()` or `Transform()` have read the setting in between.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-set.h"

#include <stdio.h>

int main( void )
{
   SetC( _SET_DATEFORMAT, "mm/dd/yyyy" );
   puts( DToC( 19901010 ) );

   return 0;
}
