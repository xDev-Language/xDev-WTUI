/*
 * $DOC$
 * $NAME$
 * AChoice
 *
 * $ONELINER$
 * Present a scrollable list of choices in a terminal window
 *
 * $SYNTAX$
 * int AChoice( int top, int left, int bottom, int right, const char *items[], int count, const xBool selectable[], AChoiceBlock userFunction, int initial, int windowRow, void *cargo );
 *
 * $ARGUMENTS$
 * `top`          - Zero-based top row. `NIL` uses 0.
 * `left`         - Zero-based left column. `NIL` uses 0.
 * `bottom`       - Inclusive bottom row, clipped to `MaxRow()`. `NIL` uses 0.
 * `right`        - Inclusive right column, clipped to `MaxCol()`. `NIL` uses 0.
 * `items`        - Array of menu labels. The first `NULL` or empty label ends the list.
 * `count`        - Maximum number of entries to read. With `NIL`, terminate the array with a `NULL` or empty label.
 * `selectable`   - An array with a `T` or `F` for each label. Pass `NULL` to enable every item.
 * `userFunction` - Optional `AChoiceBlock` callback. Pass `NULL` for the standard menu behavior.
 * `initial`      - One-based starting item. `NIL` starts at the first selectable item.
 * `windowRow`    - Requested zero-based window row for the initial highlight. `NIL` starts it as high as the list permits.
 * `cargo`        - Application data passed to `userFunction`.
 *
 * $RETURNS$
 * The one-based index of the selected item, or 0 if the menu is canceled or no item can be selected.
 *
 * $DESCRIPTION$
 * The window scrolls as the highlight moves. With the standard controls, use the arrows or Page Up and Page Down to move, Enter to select, and Esc to cancel. A double-click selects an item. The standard, enhanced, and unselected colors come from `SetColor()`.
 *
 * A callback receives the mode, current item, zero-based window row, and `cargo`. It can return `AC_SELECT`, `AC_ABORT`, `AC_CONT`, or `AC_GOTO`. Include xdev-achoice.h for the callback modes and results.
 *
 * $SEEALSO$
 * SetColor, SetKey, AtPrompt, MenuTo
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"

int main( void )
{
   const char *items[]  = { "Open", "Save", "Quit", NULL };
   int         selected = AChoice( 2, 4, 6, 24, items, NIL, NULL, NULL, NIL, NIL, NULL );

   if( selected > 0 )
      DispOutAt( 8, 4, items[ selected - 1 ], NULL );

   Inkey( 0, NIL );
   return 0;
}
