/*
 * $DOC$
 * $NAME$
 * DispCount
 *
 * $ONELINER$
 * Return the number of pending DISPEND() requests
 *
 * $SYNTAX$
 * int DispCount( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The number of open display batches. Zero means no batch is open.
 *
 * $DESCRIPTION$
 * Read the nesting depth of display batches. Each `DispBegin()` adds one level, and each matching `DispEnd()` removes one. A positive result means the outermost batch is still open, even if an inner batch has ended.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-wtui-box.h"

#include <stdio.h>

int main( void )
{
   DispBegin();
   DispBegin();
   DispBox( 1, 1, 5, 30, B_SINGLE, NULL );
   SetPos( 3, 3 );
   DispOut( "Buffered output", NULL );
   printf( "Pending updates: %d\n", DispCount() );
   DispEnd();
   DispEnd();

   Inkey( 0, NIL );

   return 0;
}
