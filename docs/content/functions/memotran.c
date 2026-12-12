/*
 * $DOC$
 * $NAME$
 * MemoTran
 *
 * $ONELINER$
 * Replace hard and soft line endings in a memo string
 *
 * $SYNTAX$
 * const char *MemoTran( const char *text, const char *hardCR, const char *softCR );
 *
 * $ARGUMENTS$
 * `text`   - Source text. `NULL` is treated as an empty string.
 * `hardCR` - Replacement string for hard line endings. `NULL` uses a semicolon.
 * `softCR` - Replacement string for soft line endings. `NULL` uses one space.
 *
 * $RETURNS$
 * A copy of the input with the line endings replaced. The result remains valid until the next `MemoTran()` call.
 *
 * $DESCRIPTION$
 * Hard line endings are CRLF, LFCR, CR, and LF. A soft line ending is U+008D or the legacy byte 0x8D followed by LF. Each complete line ending is replaced once. Pass an empty string to remove either kind of line ending.
 *
 * `MemoEdit()` preserves spaces at wrap points. A space before a soft line ending becomes two spaces with the default replacement. Pass an empty `softCR` to remove wrap markers and keep existing spaces. For example, `MemoTran(text, Eol(NULL), "")` reassembles wrapped lines and uses the platform line ending between paragraphs.
 *
 * Use `HardCR()` to turn wraps into hard line breaks while preserving existing hard line endings.
 *
 * $OUTPUT$
 * First  line;Next paragraph
 * First line;Next paragraph
 *
 * $SEEALSO$
 * HardCR, MemoEdit, MemoLine, MLCount, Eol
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

#include <stdio.h>

int main( void )
{
   const char *text = "First \xC2\x8D\nline\r\nNext paragraph";

   puts( MemoTran( text, NULL, NULL ) );
   puts( MemoTran( text, NULL, "" ) );
   return 0;
}
