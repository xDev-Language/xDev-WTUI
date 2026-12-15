/*
 * $DOC$
 * $NAME$
 * GtIsAlertMsgBox
 *
 * $ONELINER$
 * Check whether Alert() shows the system message box
 *
 * $SYNTAX$
 * xBool GtIsAlertMsgBox( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if Alert() shows the system message box, otherwise F.
 *
 * $DESCRIPTION$
 * Alert() draws its text box in the window by default. A window driver can show the message box of the system instead. A terminal driver has no message box and always returns F.
 *
 * $SEEALSO$
 * GtSetAlertMsgBox, GtMsgBox, Alert
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Alert message box: %s\n", GtIsAlertMsgBox() ? "on" : "off" );

   return 0;
}
