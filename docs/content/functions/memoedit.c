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
 * `userFunction`     - Optional `MemoEditBlock`. Use `NULL` for standard key handling or `ME_DISPLAY` to draw the text and return immediately.
 * `lineLength`       - Wrap width in columns. `NIL` uses `right - left`. A value below 1 turns wrapping off.
 * `tabSize`          - Columns between tab stops. `NIL` or a value below 1 uses 4. With wrapping on, the width is capped at `lineLength`.
 * `textBufferRow`    - One-based starting line in the text. `NIL` uses 1.
 * `textBufferColumn` - Zero-based starting column in the text. `NIL` uses 0.
 * `windowRow`        - Requested zero-based window row of the cursor. `NIL` uses 0.
 * `windowColumn`     - Requested zero-based window column of the cursor. `NIL` uses the starting text column.
 * `cargo`            - Application data passed to `userFunction`.
 *
 * $RETURNS$
 * The edited text when accepted with Ctrl+W, or a copy of the input when editing is canceled or the text is only drawn with `ME_DISPLAY`. The result remains valid until the next `MemoEdit()` call.
 *
 * $DESCRIPTION$
 * The editor copies the input to an editable text buffer and draws it in the specified rectangle using the standard `SetColor()` color. Use `SaveScreen()` and `RestScreen()` if the underlying screen needs to be restored. In browse mode, the navigation keys move through the text while the buffer stays read-only.
 *
 * Edit mode starts with the current `_SET_INSERT` setting. In insert mode, typing shifts existing text to the right. In overwrite mode, typing replaces the character at the cursor. With `_SET_SCOREBOARD` enabled, the editor shows the insert indicator and prompts for confirmation if Esc would discard edits under standard key handling.
 *
 * The editor recognizes U+008D followed by LF as a soft line ending and also accepts the legacy byte 0x8D followed by LF. When wrapping is enabled, it discards existing soft line endings and reflows the input at `lineLength`. The viewport scrolls horizontally when the cursor moves beyond the visible columns.
 *
 * When accepted, the edited text uses `Eol(text)` for hard line breaks and U+008D followed by LF for soft line breaks. Use `HardCR()` to preserve wrap points as hard line breaks or `MemoTran()` to replace the two kinds of breaks independently.
 *
 * To align coordinates with `MPosToLC()` or `MLCToPos()` when wrapping is enabled, pass the same explicit positive width and tab size to both calls. The default width is `right - left` here and 79 in the line functions. A final hard line ending creates an editable blank line that `MLCount()` omits.
 *
 * To edit a file, pass its contents to `MemoEdit()` and write the accepted result with `MemoWrit()`. The example takes an input and output path and accepts input files smaller than 64 KiB. It uses `FRead()` and `FError()` to distinguish an empty file from a read failure. Press Ctrl+W to write the output or Esc to cancel. Add `--hard-cr` after the output path to turn wrap markers into hard line breaks.
 *
 * Text can be marked and moved through the clipboard of the system with keys that Clipper left free, so the keys of Clipper stay as they are: Ctrl+C is still PgDn and Ctrl+V still toggles the insert mode. The marked text is drawn in the enhanced color of `SetColor()`. Any key other than a marking key and Ctrl+Ins ends the marking. In browse mode text can be marked and copied. The marking and clipboard keys do not go to the user function.
 *
 * Shift with a key needs a driver with its own window. The terminal driver does not tell Shift of a key: mark text there with the mouse and copy it with Ctrl+Ins.
 *
 * $KEYS$
 * | Key | Action |
 * | --- | --- |
 * | Up arrow / Ctrl+E | Move the cursor up one line in edit mode. In browse mode, scroll one line toward the beginning with the cursor on the same screen row |
 * | Down arrow / Ctrl+X | Move the cursor down one line in edit mode. In browse mode, scroll one line toward the end with the cursor on the same screen row |
 * | Left arrow / Ctrl+S | Move left one character |
 * | Right arrow / Ctrl+D | Move right one character |
 * | Ctrl+Left arrow / Ctrl+A | Move left one word |
 * | Ctrl+Right arrow / Ctrl+F | Move right one word |
 * | Home | Move to the beginning of the current line |
 * | End | Move to the end of the current line |
 * | Ctrl+Home | Move to the beginning of the current window |
 * | Ctrl+End | Move to the end of the current window |
 * | PgUp | Move up one window |
 * | PgDn | Move down one window |
 * | Ctrl+PgUp | Move to the beginning of the memo |
 * | Ctrl+PgDn | Move to the end of the memo |
 * | Return (Enter) | Move to the beginning of the next line. In insert mode, split the current line. In overwrite mode, add an empty line if the cursor is on the last line |
 * | Delete | Delete the character at the cursor |
 * | Backspace | Delete the character to the left of the cursor |
 * | Tab | Insert a tab in insert mode. Move to the next tab stop in overwrite or browse mode |
 * | Printable characters | Type a character at the cursor |
 * | Ctrl+Y | Delete the current line |
 * | Ctrl+T | Delete the word to the right of the cursor |
 * | Ctrl+B | Reflow from the current line through the end of its paragraph when `lineLength` is positive |
 * | Ctrl+V / Ins | Toggle between insert and overwrite modes |
 * | Shift + a movement key | Mark text from the cursor |
 * | Mouse | A click puts the cursor. A move with the left button held or a click with Shift marks text. A double click marks a word |
 * | Ctrl+Ins | Copy the marked text to the clipboard |
 * | Shift+Del | Cut the marked text to the clipboard |
 * | Shift+Ins | Put the text of the clipboard in at the cursor, in place of the marked text |
 * | Delete / Backspace with marked text | Delete the marked text |
 * | Printable characters with marked text | Type the character in place of the marked text |
 * | Ctrl+W | Finish editing and return the edited text |
 * | Esc | Cancel editing and return a copy of the input text |
 *
 * $CALLBACK$
 * Include `xdev-memoedit.h` for the `ME_*` constants. The callback receives `mode`, a one-based text line, a zero-based text column, and the caller's `cargo` pointer.
 *
 * | Mode | When the callback runs |
 * | --- | --- |
 * | `ME_INIT` (3) | Before the window is drawn |
 * | `ME_IDLE` (0) | When no input is pending. The editor discards the return value |
 * | `ME_UNKEY` (1) | For an unhandled or configurable key before the text buffer has been edited |
 * | `ME_UNKEYX` (2) | For an unhandled or configurable key after the text buffer has been edited |
 *
 * During `ME_INIT`, return `K_INS` to toggle insert mode in edit mode or `ME_TOGGLEWRAP` to switch word wrap. `ME_TOGGLESCROLL` requests another initialization call and leaves scrolling as it was. Return `ME_DEFAULT` to finish initialization. Include `xdev-inkey.h` for the key constants.
 *
 * In edit mode, the configurable keys are Ctrl+Y, Ctrl+T, Ctrl+B, Ctrl+V/Ins, Ctrl+W, and Esc. An applicable `SetKey()` block gets the key before the editor or its callback. The callback can return the following values for `ME_UNKEY` and `ME_UNKEYX`.
 *
 * | Return value | Action |
 * | --- | --- |
 * | `ME_DEFAULT` (0) | Run the default action for a configurable key. Esc cancels without a prompt |
 * | 1 through 31 | Run the default action for that key code |
 * | `ME_IGNORE` (32) | Ignore the key |
 * | `ME_DATA` (33) | Insert or overwrite with the character associated with the key in edit mode |
 * | `ME_TOGGLEWRAP` (34) | Toggle word wrap when the line width is positive |
 * | `ME_TOGGLESCROLL` (35) | Leave scrolling as it was |
 * | `ME_WORDRIGHT` (100) | Move right one word |
 * | `ME_BOTTOMRIGHT` (101) | Move to the end of the last visible line |
 *
 * $SEEALSO$
 * TextEdit, MemoRead, MemoWrit, MemoLine, MemoTran, HardCR, MLCount, MLCToPos, MPosToLC, FRead, FError, LastKey, Eol, Set, SetKey, SaveScreen, RestScreen
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-fileio.h"
#include "xdev-inkey.h"

#include <stdio.h>
#include <string.h>

int main( int argc, char *argv[] )
{
   char text[ 64 * 1024 ];
   int  length = 0;
   int  count;

   if( argc < 3 || argc > 4 || ( argc == 4 && strcmp( argv[ 3 ], "--hard-cr" ) != 0 ) )
   {
      fprintf( stderr, "Usage: %s INPUT OUTPUT [--hard-cr]\n", argv[ 0 ] );
      return 1;
   }

   int handle = FOpen( argv[ 1 ], FO_READ );

   if( handle == F_ERROR )
   {
      fprintf( stderr, "Cannot open %s (file error %d)\n", argv[ 1 ], FError() );
      return 1;
   }

   while( length < ( int )sizeof( text ) )
   {
      count = FRead( handle, text + length, ( int )sizeof( text ) - length );
      if( count == 0 )
         break;
      length += count;
   }

   int   readError = FError();
   xBool closed    = FClose( handle );

   if( readError || !closed )
   {
      fprintf( stderr, "Cannot finish reading %s (file error %d)\n", argv[ 1 ], readError ? readError : FError() );
      return 1;
   }
   if( length == ( int )sizeof( text ) || memchr( text, '\0', ( size_t )length ) )
   {
      fprintf( stderr, "%s must be a text file smaller than 64 KiB\n", argv[ 1 ] );
      return 1;
   }

   if( length > 0 && text[ length - 1 ] == 0x1A )
      --length;
   text[ length ] = '\0';

   const char *edited = MemoEdit( text, NIL, NIL, NIL, NIL, T, NULL, NIL, NIL, NIL, NIL, NIL, NIL, NULL );

   if( LastKey() == K_CTRL_W )
   {
      const char *output = argc == 4 ? HardCR( edited ) : edited;

      if( !MemoWrit( argv[ 2 ], output ) )
      {
         fprintf( stderr, "Cannot write %s\n", argv[ 2 ] );
         return 1;
      }
   }

   return 0;
}
