/*
 * $DOC$
 * $NAME$
 * Os
 *
 * $ONELINER$
 * Return the name of the operating system
 *
 * $SYNTAX$
 * const char *Os( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * One of the names `"Windows"`, `"Linux"`, `"Darwin"`, `"BSD"` or `"Unix"`. The result is a constant string and stays valid for the whole program.
 *
 * $DESCRIPTION$
 * The name is the system the program was compiled for. `"Darwin"` stands for macOS, `"BSD"` for FreeBSD, NetBSD, OpenBSD and DragonFly, and `"Unix"` for any other system.
 *
 * The name carries no version number of the system.
 *
 * $SEEALSO$
 * Version, NetName, GetEnv
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>
#include <string.h>

int main( void )
{
   const char *separator = IIF( strcmp( Os(), "Windows" ) == 0, "\\", "/" );

   printf( "System: %s, path separator: %s\n", Os(), separator );
   return 0;
}
