/*
 * $DOC$
 * $NAME$
 * MLCount
 *
 * $ONELINER$
 * Count the formatted lines in a memo string
 *
 * $SYNTAX$
 * int         MLCount( const char *text, int lineLength, int tabSize, int wrap );
 *
 * $ARGUMENTS$
 * `text`       - Source text. `NULL` is treated as an empty string.
 * `lineLength` - Width in columns. `NIL` or a value below 1 uses 79.
 * `tabSize`    - Columns between tab stops. `NIL` or a value below 1 uses 4. With wrapping on, the width is capped at `lineLength`.
 * `wrap`       - `T` or `NIL` enables word wrap. `F` breaks lines only at hard and soft line endings.
 *
 * $RETURNS$
 * The number of lines, or 0 for an empty string. A line ending at the end of the string adds no extra line.
 *
 * $DESCRIPTION$
 * With wrapping enabled, long lines can count as several lines. Existing soft line endings are skipped before reflow. With wrapping disabled, each hard or soft line ending divides lines independently of their width.
 *
 * Use this count as the upper bound when iterating over lines with `MemoLine()`. Pass the same width, tab size, and wrap setting to both functions.
 *
 * $SEEALSO$
 * MemoLine, MLPos, MLCToPos, MPosToLC, MemoEdit
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *text = "aaa bbb ccc";

   printf( "%d\n", MLCount( text, 5, NIL, T ) ); /* 3 */
   printf( "%d\n", MLCount( text, 5, NIL, F ) ); /* 1 */
   return 0;
}
