/*
 * $DOC$
 * $NAME$
 * GtSetAlertMsgBox
 *
 * $ONELINER$
 * Choose whether Alert() shows the system message box
 *
 * $SYNTAX$
 * void GtSetAlertMsgBox( xBool on );
 *
 * $ARGUMENTS$
 * `on` - enables the setting with `T` or disables it with `F`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * With the setting enabled, Alert() shows the message box of the system instead of its text box in the window. The setting is disabled by default. A terminal driver has no message box and ignores the setting. Check the resulting state with GtIsAlertMsgBox().
 *
 * $SEEALSO$
 * GtIsAlertMsgBox, GtMsgBox, Alert
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   xBool previous = GtIsAlertMsgBox();

   GtSetAlertMsgBox( T );
   printf( "Alert message box: %s\n", GtIsAlertMsgBox() ? "on" : "off" );
   GtSetAlertMsgBox( previous );

   return 0;
}
