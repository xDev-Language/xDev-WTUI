/*
 * $DOC$
 * $NAME$
 * MLCToPos
 *
 * $ONELINER$
 * Find the text position at a formatted line and column
 *
 * $SYNTAX$
 * int         MLCToPos( const char *text, int lineLength, int line, int col, int tabSize, int wrap );
 *
 * $ARGUMENTS$
 * `text`       - Source text. `NULL` is treated as an empty string.
 * `lineLength` - Width in columns. `NIL` or a value below 1 uses 79.
 * `line`       - One-based line number. Values below 1 use the first line.
 * `col`        - Zero-based formatted column.
 * `tabSize`    - Columns between tab stops. `NIL` or a value below 1 uses 4. With wrapping on, the width is capped at `lineLength`.
 * `wrap`       - `T` or `NIL` enables word wrap. `F` breaks lines only at hard and soft line endings.
 *
 * $RETURNS$
 * The one-based character position in the original UTF-8 string. A column in an expanded tab maps to the tab character. A column at or beyond the line end maps to the position at that boundary. A line beyond the last line maps to the position just past the text.
 *
 * $DESCRIPTION$
 * Lines and columns use the same formatting settings as `MemoLine()`. Positions count UTF-8 characters, with each character in a two-character line ending counted separately. The position can be used as the starting index in `SubStr()`.
 *
 * A round trip through `MPosToLC()` maps a column inside a tab back to the tab's starting column. At a wrap boundary, the position just after one line is the start of the next line.
 *
 * $OUTPUT$
 * Position 2 maps to line 1, column 1
 * Position 6 maps to line 2, column 0
 * Position 5 maps to line 2, column 0
 *
 * $SEEALSO$
 * MPosToLC, MLPos, MLCount, MemoLine, MemoEdit, SubStr
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   /* Two UTF-8 letters surround a tab, 'b', and CRLF. */
   const char *text    = "\xC4\x85\tb\r\n\xC5\xBC";
   const char *wrapped = "aaa bbb";
   int         position;
   int         line;
   int         col;

   position = MLCToPos( text, 20, 1, 2, 4, T );
   MPosToLC( text, 20, position, 4, T, &line, &col );
   printf( "Position %d maps to line %d, column %d\n", position, line, col );

   position = MLCToPos( text, 20, 2, 0, 4, T );
   MPosToLC( text, 20, position, 4, T, &line, &col );
   printf( "Position %d maps to line %d, column %d\n", position, line, col );

   position = MLCToPos( wrapped, 5, 1, 4, 4, T );
   MPosToLC( wrapped, 5, position, 4, T, &line, &col );
   printf( "Position %d maps to line %d, column %d\n", position, line, col );

   return 0;
}
