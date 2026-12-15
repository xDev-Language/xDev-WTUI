/*
 * $DOC$
 * $NAME$
 * Version
 *
 * $ONELINER$
 * Return the name and the version of the library
 *
 * $SYNTAX$
 * const char *Version( void );
 *
 * $ARGUMENTS$
 * No arguments.
 *
 * $RETURNS$
 * Text of the form `"xDev-WTUI 0.0.0 Alfa"`. The result is a constant string and stays valid for the whole program.
 *
 * $DESCRIPTION$
 * The text is the name of the library, three numbers divided by dots and the status of the release. The numbers and the status are the macros `XDEV_WTUI_VERSION_MAJOR`, `XDEV_WTUI_VERSION_MINOR`, `XDEV_WTUI_VERSION_RELEASE` and `XDEV_WTUI_VERSION_STATUS` of `xdev-wtui.h`.
 *
 * `Version()` tells the version of the library the program was linked with. Use the macros to test the version of the header at compile time.
 *
 * $SEEALSO$
 * Os
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%s on %s\n", Version(), Os() );
   return 0;
}
