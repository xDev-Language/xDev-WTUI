/*
 * $DOC$
 * $NAME$
 * GtSetStdOutConsole
 *
 * $ONELINER$
 * Choose where OutStd() sends output
 *
 * $SYNTAX$
 * void GtSetStdOutConsole( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls whether OutStd() writes to the terminal window. With the setting disabled, OutStd() writes to stdout. Check the resulting state with GtIsStdOutConsole().
 *
 * $SEEALSO$
 * GtIsStdOutConsole
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   xBool previous = GtIsStdOutConsole();

   GtSetStdOutConsole( T );
   OutStd( "Output in the terminal window." );
   Inkey( 2, NIL );
   GtSetStdOutConsole( previous );

   return 0;
}
