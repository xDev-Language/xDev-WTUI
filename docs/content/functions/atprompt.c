/*
 * $DOC$
 * $NAME$
 * AtPrompt
 *
 * $ONELINER$
 * Draw a prompt and register it for the next MenuTo menu
 *
 * $SYNTAX$
 * void AtPrompt( int row, int col, const char *prompt, const char *message );
 *
 * $ARGUMENTS$
 * `row`     - Zero-based screen row of the prompt.
 * `col`     - Zero-based screen column of the prompt.
 * `prompt`  - Menu label. `NULL` draws an empty label.
 * `message` - Help text to show when the prompt is highlighted. Pass `NULL` for no message.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * The prompt is drawn in the standard `SetColor()` color, with the cursor left immediately after the label. Prompts are copied and kept in call order until `MenuTo()` runs the menu.
 *
 * $SEEALSO$
 * MenuTo, AChoice, SetColor, DispOutAt
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   AtPrompt( 2, 4, "Open", "Open a file" );
   AtPrompt( 3, 4, "Quit", "Leave this menu" );

   return MenuTo( 1 ) == 1 ? 0 : 1;
}
