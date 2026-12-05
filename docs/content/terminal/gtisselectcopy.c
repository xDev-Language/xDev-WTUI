/*
 * $DOC$
 * $NAME$
 * GtIsSelectCopy
 *
 * $ONELINER$
 * Check whether mouse selection copies text
 *
 * $SYNTAX$
 * xBool GtIsSelectCopy( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if mouse selection copies text, otherwise F.
 *
 * $DESCRIPTION$
 * Controls automatic copying of text selected with the mouse to the clipboard.
 *
 * $SEEALSO$
 * GtSetSelectCopy
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Select Copy state: %s\n", GtIsSelectCopy() ? "on" : "off" );

   return 0;
}
