/*
 * $DOC$
 * $NAME$
 * NetName
 *
 * $ONELINER$
 * Return the name of the computer on the network
 *
 * $SYNTAX$
 * const char *NetName( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * The name of the computer as UTF-8 text, or an empty string when the system does not give it. The result remains valid until the next `NetName()` call.
 *
 * $DESCRIPTION$
 * On Windows the result is the NetBIOS name of the computer, up to 15 characters. On other systems it is the host name.
 *
 * Use it to tell workstations apart, for example to write down which computer holds a lock on a record or to name a temporary file.
 *
 * $SEEALSO$
 * GetEnv, Os
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *station = NetName();

   printf( "Workstation: %s\n", IIF( *station, station, "(no name)" ) );
   return 0;
}
