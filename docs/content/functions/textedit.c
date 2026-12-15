/*
 * $DOC$
 * $NAME$
 * TextEdit
 *
 * $ONELINER$
 * Edit or browse text with marking, the clipboard and undo
 *
 * $SYNTAX$
 * const char *TextEdit( const char *text, int top, int left, int bottom, int right, int editMode, int tabSize );
 *
 * $ARGUMENTS$
 * `text`     - Initial text, UTF-8. `NULL` starts with an empty text.
 * `top`      - Zero-based top row. `NIL` uses 0.
 * `left`     - Zero-based left column. `NIL` uses 0.
 * `bottom`   - Inclusive bottom row. `NIL` or an oversized value uses `MaxRow()`.
 * `right`    - Inclusive right column. `NIL` or an oversized value uses `MaxCol()`.
 * `editMode` - `T` or `NIL` to allow editing, or `F` to browse the text. In browse mode text can still be marked and copied.
 * `tabSize`  - Columns between tab stops. `NIL` or a value below 1 uses 4.
 *
 * $RETURNS$
 * The edited text when ended with Ctrl+S, or a copy of the input when given up with Esc. The result remains valid until the next `TextEdit()` call.
 *
 * $DESCRIPTION$
 * `TextEdit()` is an editor with the keys of today: Shift with a movement key marks text, Ctrl+C, Ctrl+X and Ctrl+V work with the clipboard of the system, Ctrl+Z and Ctrl+Y take a change back and make it again. `MemoEdit()` keeps the keys of Clipper.
 *
 * The text is drawn in the given rectangle in the standard color of `SetColor()`, the marked text in the enhanced color. The window gets no border and the screen under it is not saved: draw a frame with `DispBox()` and use `SaveScreen()` and `RestScreen()` when the screen has to come back.
 *
 * Lines do not wrap. The window scrolls across when the cursor leaves the visible columns. Tabs stay in the text as tab characters and reach the next tab stop on the screen. A soft line ending of `MemoEdit()` in the input is dropped.
 *
 * Insert mode is on at the start. It belongs to `TextEdit()` alone and does not follow `_SET_INSERT`. The cursor is a block while insert mode is off. The shape of the cursor from before the call comes back at the end.
 *
 * Up to 64 changes can be taken back. Characters typed one after another into a word count as one change.
 *
 * The mouse works as well: a click puts the cursor, a click with Shift or a move with the button held marks text, a double click marks a word, the wheel moves the cursor by three lines.
 *
 * When ended with Ctrl+S, the result has the line endings of the input, as `Eol( text )` tells them. `LastKey()` is `K_ESC` when the editor was given up. Blocks of `SetKey()` run for their keys.
 *
 * All keys below work with a driver that has its own window. The terminal driver tells Ctrl of a letter, so Ctrl+C, Ctrl+X, Ctrl+V, Ctrl+Z, Ctrl+Y, Ctrl+A and Ctrl+S work there too, and Ctrl+Ins copies. It does not tell Shift of a key: mark text there with the mouse or with Ctrl+A.
 *
 * Outside Windows the terminal driver cannot read the clipboard of the system. Ctrl+V gives there what the program copied itself, and the terminal pastes the clipboard of the system by its own key.
 *
 * $KEYS$
 * | Key | Action |
 * | --- | --- |
 * | Arrows | Move by one character or one line |
 * | Home / End | Move to the beginning or to the end of the line |
 * | PgUp / PgDn | Move up or down one window |
 * | Ctrl+Left arrow / Ctrl+Right arrow | Move by one word |
 * | Ctrl+Home / Ctrl+End | Move to the beginning or to the end of the text |
 * | Shift + a movement key | Mark text from the cursor |
 * | Ctrl+A | Mark the whole text |
 * | Ctrl+C / Ctrl+Ins | Copy the marked text to the clipboard |
 * | Ctrl+X / Shift+Del | Cut the marked text to the clipboard |
 * | Ctrl+V / Shift+Ins | Put the text of the clipboard in, in place of the marked text |
 * | Ctrl+Z | Take the last change back |
 * | Ctrl+Y / Ctrl+Shift+Z | Make the change again |
 * | Delete | Delete the marked text or the character at the cursor |
 * | Backspace | Delete the marked text or the character to the left of the cursor |
 * | Ctrl+Delete / Ctrl+Backspace | Delete the word to the right or to the left of the cursor |
 * | Return (Enter) | Split the line |
 * | Tab | Insert a tab |
 * | Printable characters | Type a character at the cursor, in place of the marked text |
 * | Ins | Toggle between insert and overwrite modes |
 * | Ctrl+S | Finish editing and return the edited text |
 * | Esc | Give up and return a copy of the input text |
 *
 * $SEEALSO$
 * MemoEdit, SetColor, SaveScreen, RestScreen, Eol, LastKey, SetKey, GtKeyMod
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-box.h"
#include "xdev-inkey.h"

int main( void )
{
   const char *text;

   // the text in W+/B, the marked text in N/W*
   SetColor( "W+/B,N/W*" );
   DispBox( 1, 0, MaxRow() - 1, MaxCol(), B_SINGLE, NULL );
   DispOutAt( MaxRow(), 1, "Ctrl+S saves   Esc gives up", NULL );

   text = TextEdit( "The first line\nThe second line\n", 2, 1, MaxRow() - 2, MaxCol() - 1, T, NIL );

   SetPos( MaxRow(), 1 );
   if( LastKey() == K_ESC )
      DispOutF( NULL, "Given up. A key ends.         " );
   else
      DispOutF( NULL, "Saved: %d characters. A key ends.", Len( text ) );

   Inkey( 0, NIL );
   return 0;
}
