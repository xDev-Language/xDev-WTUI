/*
 * $DOC$
 * $NAME$
 * ATokens
 *
 * $ONELINER$
 * Split text into an array of tokens
 *
 * $SYNTAX$
 * ITEM *ATokens( const char *text, const char *delimiter );
 *
 * $ARGUMENTS$
 * `text`      - Text to split. `NULL` is treated as an empty string.
 * `delimiter` - Exact separator text. `NULL` splits at CRLF, LFCR, LF, or CR. An empty separator leaves the text intact.
 *
 * $RETURNS$
 * A new array of string items. Release it with `ItemRelease()`.
 *
 * $DESCRIPTION$
 * Empty fields are retained between consecutive separators and after a trailing separator. Empty input produces an array containing one empty string.
 *
 * $SEEALSO$
 * ArrayLen, ArrayGetCPtr, ItemRelease, Eol
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   ITEM *parts = ATokens( "red,,blue", "," );

   for( int64_t i = 1; i <= ArrayLen( parts ); ++i )
      printf( "[%s]\n", ArrayGetCPtr( parts, ( size_t )i ) );

   ItemRelease( parts );
   return 0;
}
