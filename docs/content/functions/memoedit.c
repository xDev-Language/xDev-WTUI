/*
 * $DOC$
 * $NAME$
 * MemoEdit
 *
 * $ONELINER$
 * Edit or browse text in a terminal window
 *
 * $SYNTAX$
 * const char *MemoEdit( const char *text, int top, int left, int bottom, int right, int editMode, MemoEditBlock userFunction, int lineLength, int tabSize, int textBufferRow, int textBufferColumn, int windowRow, int windowColumn, void *cargo );
 *
 * $ARGUMENTS$
 * `text`             - Initial text. `NULL` starts with an empty buffer.
 * `top`              - Zero-based top row. `NIL` uses 0.
 * `left`             - Zero-based left column. `NIL` uses 0.
 * `bottom`           - Inclusive bottom row. `NIL` or an oversized value uses `MaxRow()`.
 * `right`            - Inclusive right column. `NIL` or an oversized value uses `MaxCol()`.
 * `editMode`         - `T` or `NIL` to allow editing, or `F` to browse the text.
 * `userFunction`     - Optional `MemoEditBlock`. Use `NULL` for the standard editor or `ME_DISPLAY` to draw the text and return immediately.
 * `lineLength`       - Wrap width in columns. `NIL` uses `right - left`. A value below 1 turns wrapping off.
 * `tabSize`          - Tab width in columns. `NIL` or a value below 1 uses 4.
 * `textBufferRow`    - One-based starting line in the text. `NIL` uses 1.
 * `textBufferColumn` - Zero-based starting column in the text. `NIL` uses 0.
 * `windowRow`        - Requested zero-based window row of the cursor. `NIL` uses 0.
 * `windowColumn`     - Requested zero-based window column of the cursor. `NIL` uses the starting text column.
 * `cargo`            - Application data passed to `userFunction`.
 *
 * $RETURNS$
 * The saved text when editing is accepted, or a copy of the input text when canceled. The result remains valid until the next `MemoEdit()` call.
 *
 * $DESCRIPTION$
 * The editor draws directly into the specified rectangle in the standard `SetColor()` color. Ctrl+W accepts the edited text. Esc cancels editing. Hard line breaks use `Eol()` and wrap markers are written as U+008D followed by LF.
 *
 * Include xdev-wtui-memoedit.h for the callback and display constants. The callback receives a mode, one-based text line, zero-based text column, and `cargo`. Modes include `ME_INIT`, `ME_IDLE`, `ME_UNKEY`, and `ME_UNKEYX`.
 *
 * $SEEALSO$
 * MemoRead, MemoWrit, Eol, SetKey
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   const char *edited = MemoEdit(
      "First line\nSecond line", 1, 2, 8, 45, T, NULL,
      NIL, NIL, NIL, NIL, NIL, NIL, NULL
   );

   DispOutAt( 10, 2, edited, NULL );
   Inkey( 0, NIL );
   return 0;
}
