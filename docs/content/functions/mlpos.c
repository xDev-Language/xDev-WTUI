/*
 * $DOC$
 * $NAME$
 * MLPos
 *
 * $ONELINER$
 * Find the starting position of a formatted memo line
 *
 * $SYNTAX$
 * int         MLPos( const char *text, int lineLength, int line, int tabSize, int wrap );
 *
 * $ARGUMENTS$
 * `text`       - Source text. `NULL` is treated as an empty string.
 * `lineLength` - Width in columns. `NIL` or a value below 1 uses 79.
 * `line`       - One-based line number. Values below 1 use the first line.
 * `tabSize`    - Columns between tab stops. `NIL` or a value below 1 uses 4. With wrapping on, the width is capped at `lineLength`.
 * `wrap`       - `T` or `NIL` enables word wrap. `F` breaks lines only at hard and soft line endings.
 *
 * $RETURNS$
 * The one-based character position of column 0 in the requested line. A line beyond the last line returns the position just past the text. An empty string returns 1.
 *
 * $DESCRIPTION$
 * This is equivalent to calling `MLCToPos()` with column 0. Line numbering follows the same formatting settings as `MemoLine()`. Use the returned position with `SubStr()` to read from the beginning of that line in the original text.
 *
 * $SEEALSO$
 * MLCToPos, MPosToLC, MLCount, MemoLine, SubStr
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *text     = "aaa bbb ccc";
   int         position = MLPos( text, 5, 2, NIL, T );

   printf( "%s\n", SubStr( text, position, 3 ) ); /* bbb */
   return 0;
}
