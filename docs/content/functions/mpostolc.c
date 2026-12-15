/*
 * $DOC$
 * $NAME$
 * MPosToLC
 *
 * $ONELINER$
 * Map a text position to a formatted line and column
 *
 * $SYNTAX$
 * void        MPosToLC( const char *text, int lineLength, int position, int tabSize, int wrap, int *line, int *col );
 *
 * $ARGUMENTS$
 * `text`       - Source text. `NULL` is treated as an empty string.
 * `lineLength` - Width in columns. `NIL` or a value below 1 uses 79.
 * `position`   - One-based character position in the UTF-8 string.
 * `tabSize`    - Columns between tab stops. `NIL` or a value below 1 uses 4. With wrapping on, the width is capped at `lineLength`.
 * `wrap`       - `T` or `NIL` enables word wrap. `F` breaks lines only at hard and soft line endings.
 * `line`       - Output for the one-based line number. Pass `NULL` to skip it.
 * `col`        - Output for the zero-based formatted column. Pass `NULL` to skip it.
 *
 * $DESCRIPTION$
 * Use the same width, tab size, and wrap setting as `MemoLine()` or `MLCToPos()`. Tabs advance to the next tab stop in the formatted column. Each character in a two-character line ending counts toward the source position.
 *
 * Positions at or below 1 map to the start of the first line. Positions past the text map to the end of the last counted line. An empty string gives line 1 and column 0.
 *
 * To use the outputs as the starting row and column in a wrapping `MemoEdit()` window, pass the same positive width and tab size explicitly. `NIL` uses 79 here and `right - left` in the editor. A final hard line ending creates a blank line in the editor. `MPosToLC()` maps the position just past that ending to the end of the previous line.
 *
 * $SEEALSO$
 * MLCToPos, MLPos, MLCount, MemoLine, MemoEdit, At
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *text = "aaa bbb ccc";
   int         line;
   int         col;

   MPosToLC( text, 5, 10, NIL, T, &line, &col );
   printf( "%d %d\n", line, col ); /* 3 1 */
   return 0;
}
