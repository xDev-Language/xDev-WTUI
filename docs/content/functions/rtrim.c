/*
 * $DOC$
 * $NAME$
 * RTrim
 *
 * $ONELINER$
 * Remove the spaces at the end of a string
 *
 * $SYNTAX$
 * const char *RTrim( const char *text );
 *
 * $ARGUMENTS$
 * `text` - UTF-8 text. `NULL` is treated as an empty string.
 *
 * $RETURNS$
 * The text without trailing spaces. The result remains valid until the next `RTrim()` call.
 *
 * $DESCRIPTION$
 * Only spaces are removed, tabs and line ends stay. Use it on fields of a fixed width before joining them with other text. `OsTrim()` does the same and stands for `Trim()` of xBase.
 *
 * $SEEALSO$
 * LTrim, AllTrim, OsTrim
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "%s, Anna\n", RTrim( "Kowalska       " ) );
   return 0;
}
