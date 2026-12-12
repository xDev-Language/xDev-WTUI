/*
 * $DOC$
 * $NAME$
 * RAt
 *
 * $ONELINER$
 * Find the last occurrence of a substring
 *
 * $SYNTAX$
 * int RAt( const char *search, const char *text );
 *
 * $ARGUMENTS$
 * `search` - Text to look for.
 * `text`   - UTF-8 text to search in.
 *
 * $RETURNS$
 * The position of the last occurrence, counted in characters from 1. 0 when `search` is not in `text` or is empty.
 *
 * $DESCRIPTION$
 * The search is case sensitive. Use it to split a text at its last delimiter, for example a path into a directory and a file name.
 *
 * $SEEALSO$
 * At, SubStr, Left, Right
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *path  = "src/gtwvt/gtwvt.c";
   int         slash = RAt( "/", path );

   printf( "File name: %s\n", SubStr( path, slash + 1, NIL ) );
   return 0;
}
