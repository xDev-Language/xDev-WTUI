/*
 * $DOC$
 * $NAME$
 * GtSetStdErrConsole
 *
 * $ONELINER$
 * Choose where OutErr() sends output
 *
 * $SYNTAX$
 * void GtSetStdErrConsole( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * Controls whether OutErr() writes to the terminal window. With the setting disabled, OutErr() writes to stderr. Check the resulting state with GtIsStdErrConsole().
 *
 * $SEEALSO$
 * GtIsStdErrConsole
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   xBool previous = GtIsStdErrConsole();

   GtSetStdErrConsole( T );
   OutErr( "A diagnostic in the terminal window." );
   Inkey( 2, NIL );
   GtSetStdErrConsole( previous );

   return 0;
}
