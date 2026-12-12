/*
 * $DOC$
 * $NAME$
 * FkMax
 *
 * $ONELINER$
 * Return number of function keys as a constant
 *
 * $SYNTAX$
 * int FkMax( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * 40.
 *
 * $DESCRIPTION$
 * Use this constant to bound a loop that generates compatible function-key names with `FkLabel()`. It describes the range of those labels. The active driver and input device determine which key events the application can receive.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Function keys: %d\n", FkMax() );

   return 0;
}
