/*
 * $DOC$
 * $NAME$
 * OsTrim
 *
 * $ONELINER$
 * Remove the spaces at the end of a string, as Trim() of xBase
 *
 * $SYNTAX$
 * const char *OsTrim( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 text. `NULL` is treated as an empty string.
 *
 * $RETURNS$
 * The text without trailing spaces. The result remains valid until the next `OsTrim()` call.
 *
 * $DESCRIPTION$
 * `OsTrim()` does the same as `RTrim()`: only spaces are removed, tabs and line ends stay. It stands for `Trim()` of xBase, because the name `Trim` collides with another name on Linux.
 *
 * The function keeps its own buffer, so one expression can use a result of `OsTrim()` and a result of `RTrim()` together.
 *
 * $SEEALSO$
 * RTrim, LTrim, AllTrim
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "[%s]\n", OsTrim( "Kowalski      " ) );
   return 0;
}
