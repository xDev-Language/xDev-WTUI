/*
 * $DOC$
 * $NAME$
 * GtPasteClipboard
 *
 * $ONELINER$
 * Queue clipboard text as keyboard input
 *
 * $SYNTAX$
 * xBool GtPasteClipboard( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * T if the driver reports success, otherwise F.
 *
 * $DESCRIPTION$
 * Adds clipboard text to the terminal input buffer, after the text of an earlier paste that is still waiting. Consume the queued characters with Inkey().
 *
 * $SEEALSO$
 * GtGetClipboard, GtKeyChar, Inkey
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   if( GtPasteClipboard() )
   {
      int key = Inkey( NIL, NIL );

      if( key )
         puts( GtKeyChar( key ) );
   }

   return 0;
}
