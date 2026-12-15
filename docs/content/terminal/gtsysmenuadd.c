/*
 * $DOC$
 * $NAME$
 * GtSysMenuAdd
 *
 * $ONELINER$
 * Add or remove a command in the window system menu
 *
 * $SYNTAX$
 * xBool GtSysMenuAdd( int key, const char *caption );
 *
 * $ARGUMENTS$
 * `key`     - is the input code to queue when the command is selected.
 * `caption` - is the menu label. Pass `NULL` to remove the command for this key.
 *
 * $RETURNS$
 * T if the driver reports success, otherwise F.
 *
 * $DESCRIPTION$
 * On supported drivers, the application reads the queued code through Inkey() as it would a keyboard event.
 *
 * $SEEALSO$
 * Inkey, GtGetCloseMode
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   if( !GtSysMenuAdd( 'M', "Show status" ) )
   {
      puts( "The driver did not add the command." );
      return 1;
   }
   QOut( "Choose Show status from the system menu within five seconds." );
   if( Inkey( 5, NIL ) == 'M' )
      puts( "System menu command received." );
   GtSysMenuAdd( 'M', NULL );

   return 0;
}
