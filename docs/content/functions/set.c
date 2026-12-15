/*
 * $DOC$
 * $NAME$
 * Set
 *
 * $ONELINER$
 * Inspect or change a system setting
 *
 * $SYNTAX$
 * int Set( int specifier, int value );
 *
 * $ARGUMENTS$
 * `specifier` - _SET_CANCEL, _SET_CURSOR, _SET_EVENTMASK, _SET_EPOCH or _SET_EXACT, from xdev-set.h.
 * `value`     - New setting value, or NIL to read it without changing it.
 *
 * $RETURNS$
 * The previous setting value, or NIL for an unsupported specifier.
 *
 * $DESCRIPTION$
 * Use a constant from `xdev-set.h` to read or change a numeric or logical setting. Pass `NIL` to read it. To change it temporarily, keep the previous value returned by the setter and pass that value back when done.
 *
 * Besides `_SET_CANCEL`, `_SET_CURSOR`, `_SET_EVENTMASK`, `_SET_EPOCH` and `_SET_EXACT`, the numeric and logical interface handles `_SET_FIXED` and `_SET_DECIMALS` for number formatting. `_SET_DECIMALS` accepts 0 to 255 and stores a larger value as 255. It also handles `_SET_BELL`, `_SET_CONFIRM`, `_SET_ESCAPE`, `_SET_INSERT`, `_SET_EXIT` and `_SET_SCOREBOARD` for READ behavior.
 *
 * Use `SetC()` for string settings such as the date format or palette.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-set.h"

#include <stdio.h>

int main( void )
{
   int previous = Set( _SET_EPOCH, 1950 );
   printf( "Current epoch: %d\n", Set( _SET_EPOCH, NIL ) );
   Set( _SET_EPOCH, previous );

   return 0;
}
