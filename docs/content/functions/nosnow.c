/*
 * $DOC$
 * $NAME$
 * NoSnow
 *
 * $ONELINER$
 * Accept the legacy snow-suppression setting
 *
 * $SYNTAX$
 * void NoSnow( xBool toggle );
 *
 * $ARGUMENTS$
 * `toggle` - Historical snow-suppression request, T to enable or F to disable.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * The xBase setting controlled visual interference during updates on legacy text hardware. xDev-WTUI accepts the call for compatibility and leaves rendering unchanged.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   NoSnow( T );
   DispOut( "Screen output with snow suppression requested.", NULL );

   Inkey( 0, NIL );

   return 0;
}
