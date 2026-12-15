/*
 * $DOC$
 * $NAME$
 * MenuTo
 *
 * $ONELINER$
 * Run a lightbar menu built with AtPrompt
 *
 * $SYNTAX$
 * int MenuTo( int choice );
 *
 * $ARGUMENTS$
 * `choice` - One-based initial prompt. Values below 1 select the first prompt and values above the count select the last.
 *
 * $RETURNS$
 * The one-based index of the selected prompt, or 0 if the menu is canceled or empty.
 *
 * $DESCRIPTION$
 * Add prompts with `AtPrompt()` in the desired order. Use the arrow keys to move, Enter to choose, and Esc to cancel. A prompt’s initial letter or a double-click can also choose it.
 *
 * The highlight uses `SetColor()` and `_SET_INTENSITY`. `_SET_MESSAGE` selects the help row, with 0 disabling messages, and `_SET_MCENTER` controls centering. `_SET_WRAP` controls whether arrow navigation wraps. Each call consumes the registered prompts.
 *
 * $SEEALSO$
 * AtPrompt, AChoice, Set, SetKey, SetColor
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   AtPrompt( 2, 4, "Open", "Open a file" );
   AtPrompt( 3, 4, "Quit", "Leave this menu" );

   int choice = MenuTo( 1 );
   DispOutAt( 5, 4, choice == 1 ? "Open selected" : "Menu closed", NULL );
   Inkey( 0, NIL );
   return 0;
}
