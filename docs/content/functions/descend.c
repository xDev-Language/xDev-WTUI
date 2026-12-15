/*
 * $DOC$
 * $NAME$
 * Descend
 *
 * $ONELINER$
 * Make a sort key that orders strings from the last to the first
 *
 * $SYNTAX$
 * const char *Descend( const char *text );
 *
 * $ARGUMENTS$
 * `text` - Text to convert. `NULL` is treated as an empty string.
 *
 * $RETURNS$
 * The key: a string of the same length in bytes. The result remains valid until the next `Descend()` call.
 *
 * $DESCRIPTION$
 * Each byte `b` of the text becomes `256 - b`, so keys compared with `strcmp()` order the texts in descending order. The key is for comparing only: it is not UTF-8 any more and should not be displayed.
 *
 * For a descending order of numbers compare their negative values, and for logical values their opposites.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>
#include <string.h>

int main( void )
{
   char adams[ 16 ];
   char baker[ 16 ];

   /* The result is valid until the next call, so each key is copied */
   snprintf( adams, sizeof( adams ), "%s", Descend( "Adams" ) );
   snprintf( baker, sizeof( baker ), "%s", Descend( "Baker" ) );

   printf( "With descending keys Adams comes %s Baker\n", strcmp( adams, baker ) > 0 ? "after" : "before" );
   return 0;
}
