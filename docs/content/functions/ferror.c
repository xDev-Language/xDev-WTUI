/*
 * $DOC$
 * $NAME$
 * FError
 *
 * $ONELINER$
 * Read the status of the last binary file operation
 *
 * $SYNTAX$
 * int FError( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * 0 for success or a file error code.
 *
 * $DESCRIPTION$
 * Check this status immediately after `FOpen()`, `FRead()`, `FSeek()`, or `FClose()`. Common codes include 2 for a missing file, 5 for access denied, and 6 for an invalid handle. Windows can also return native system error codes.
 *
 * $SEEALSO$
 * FOpen, FRead, FSeek, FClose
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-wtui-fileio.h"

#include <stdio.h>

int main( void )
{
   int handle = FOpen( "README.md", FO_READ );

   if( handle == F_ERROR )
   {
      fprintf( stderr, "File error %d\n", FError() );
      return 1;
   }

   return FClose( handle ) ? 0 : 1;
}
