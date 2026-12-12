/*
 * $DOC$
 * $NAME$
 * MemoLine
 *
 * $ONELINER$
 * Extract a formatted line from a memo string
 *
 * $SYNTAX$
 * const char *MemoLine( const char *text, int lineLength, int lineNumber, int tabSize, int wrap );
 *
 * $ARGUMENTS$
 * `text`       - Source text. `NULL` is treated as an empty string.
 * `lineLength` - Width in columns. `NIL` or a value below 1 uses 79.
 * `lineNumber` - One-based line number. Pass 1 for the first line.
 * `tabSize`    - Columns between tab stops. `NIL` or a value below 1 uses 4. With wrapping on, the width is capped at `lineLength`.
 * `wrap`       - `T` or `NIL` enables word wrap. `F` breaks lines only at hard and soft line endings.
 *
 * $RETURNS$
 * The requested line with tabs expanded to spaces and the result padded or clipped to `lineLength` columns. An invalid or missing line returns an empty string. Copy the result if it needs to survive another `MemoLine()` call.
 *
 * $DESCRIPTION$
 * With wrapping enabled, existing soft line endings are ignored and lines wrap at spaces or tabs where possible. Words longer than the line width can span multiple lines. With wrapping disabled, text past the requested width is clipped, and the next line starts after the next line ending.
 *
 * To display a memo line by line, call `MLCount()` and extract lines 1 through that count using the same width, tab size, and wrapping setting.
 *
 * $SEEALSO$
 * MLCount, MLPos, MLCToPos, MPosToLC, MemoEdit
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *text  = "aaa bbb ccc";
   const int   width = 5;
   int         count = MLCount( text, width, NIL, T );

   for( int line = 1; line <= count; ++line )
      printf( "[%s]\n", MemoLine( text, width, line, NIL, T ) );

   return 0;
}
