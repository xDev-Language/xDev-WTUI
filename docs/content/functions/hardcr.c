/*
 * $DOC$
 * $NAME$
 * HardCR
 *
 * $ONELINER$
 * Turn memo wrap markers into hard line breaks
 *
 * $SYNTAX$
 * const char *HardCR( const char *text );
 *
 * $ARGUMENTS$
 * `text` - Source text. `NULL` is treated as an empty string.
 *
 * $RETURNS$
 * The text with each soft line ending replaced by a hard line ending. The result remains valid until the next `HardCR()` call.
 *
 * $DESCRIPTION$
 * Convert the soft line endings produced by `MemoEdit()` before displaying or exporting text that should keep its wrap points as line breaks. A soft line ending consists of U+008D or the legacy byte 0x8D followed by LF. A standalone soft carriage return is kept as ordinary text.
 *
 * Existing hard line endings are preserved. For replacements, CRLF takes precedence if present, followed by LF, then CR. If the text contains only soft line endings or has no line breaks, the platform default from `Eol(NULL)` is used.
 *
 * $SEEALSO$
 * MemoTran, MemoEdit, MemoWrit, Eol
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *text = "First\xC2\x8D\nSecond\nThird";

   puts( HardCR( text ) );
   return 0;
}
