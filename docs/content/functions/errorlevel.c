/*
 * $DOC$
 * $NAME$
 * ErrorLevel
 *
 * $ONELINER$
 * Set the code that the program ends with
 *
 * $SYNTAX$
 * int ErrorLevel( int newLevel );
 *
 * $ARGUMENTS$
 * `newLevel` - New exit code. `NIL` leaves the code unchanged.
 *
 * $RETURNS$
 * The exit code that was set before the call. It is 0 at the start of the program.
 *
 * $DESCRIPTION$
 * The exit code goes to the process that started the program, for example to a shell script that tests it. The library uses the code when it ends the program itself: by Alt+C or Ctrl+Break (see `SetCancel()`), by the close button of the window, and by Quit in the default error handler, which sets the code to 1 first.
 *
 * A program that leaves `main()` by `return` ends with the value it returns, so return `ErrorLevel( NIL )` to pass the code on.
 *
 * The value is not checked. Keep it between 0 and 255, because systems other than Windows pass only the lowest 8 bits.
 *
 * $SEEALSO$
 * SetCancel, Alert
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   // Alt+C or the close button in the middle of the work ends with 2
   ErrorLevel( 2 );
   DispOutAt( 2, 4, "Working... press a key when the work is done.", NULL );
   Inkey( 0, NIL );
   ErrorLevel( 0 );

   return ErrorLevel( NIL );
}
