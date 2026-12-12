/*
 * $DOC$
 * $NAME$
 * Soundex
 *
 * $ONELINER$
 * Convert a string to a code of how it sounds
 *
 * $SYNTAX$
 * const char *Soundex( const char *text );
 *
 * $ARGUMENTS$
 * `text` - The word to encode. `NULL` is treated as an empty string.
 *
 * $RETURNS$
 * A code of four characters: the first letter of the word and three digits. `"0000"` when the text has no letter. The result remains valid until the next `Soundex()` call.
 *
 * $DESCRIPTION$
 * Words that sound alike in English get the same code, so a name can be found in spite of a spelling mistake. After the first letter each next letter gives a digit: B F P V 1, C G J K Q S X Z 2, D T 3, L 4, M N 5, R 6. The vowels and H, W, Y give none. Neighbouring letters with the same digit give it once, and a short code is filled with zeros.
 *
 * Characters that are not letters are left out. Polish letters count as their Latin letters.
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   printf( "Robert: %s\n", Soundex( "Robert" ) );
   printf( "Rupert: %s\n", Soundex( "Rupert" ) );
   return 0;
}
