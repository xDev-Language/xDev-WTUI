/*
 * $DOC$
 * $NAME$
 * GuiApplyKey
 *
 * $ONELINER$
 * Apply a key or mouse event to the control attached to a Get
 *
 * $SYNTAX$
 * xBool GuiApplyKey( Get *get, int key, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
 *
 * $ARGUMENTS$
 * `get`      - the Get receiving the input event.
 * `key`      - the event code returned by `Inkey()`.
 * `getList`  - the array of Get objects for the READ, or `NULL` when handling one Get on its own.
 * `count`    - the number of Get objects in `getList`.
 * `menu`     - the READ’s top bar menu, or `NULL` for none.
 * `msgRow`   - the screen row for messages. See `ReadModal()`.
 * `msgLeft`  - the left column of the message row. See `ReadModal()`.
 * `msgRight` - the right column of the message row. See `ReadModal()`.
 * `msgColor` - the message color, or `NULL` for the current color. See `ReadModal()`.
 *
 * $RETURNS$
 * T for a valid Get, or F if `get` is NULL.
 *
 * $DESCRIPTION$
 * During a READ, registered key callbacks, Get accelerators, and top bar menu actions are checked before the control handles the event. Space toggles a check box, and directional keys or accelerators can change the selection in a list box or radio group. Navigation can set the Get’s exit state. A Get without an attached control is handled by `GetApplyKey()`.
 *
 * $SEEALSO$
 * GuiReader, GetApplyKey, GetDoSetKey, GetGetExitState, ReadModal
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-classes.h"
#include "xdev-inkey.h"

int main( void )
{
   xBool     enabled  = F;
   Get      *get      = GetNewL( 3, 5, &enabled, "enabled", NULL );
   CheckBox *checkBox = CheckBoxNew( 3, 5, "&Enabled", NULL );

   if( !get || !checkBox || !GetSetCheckBox( get, checkBox ) )
   {
      CheckBoxFree( checkBox );
      GetFree( get );
      return 1;
   }

   GetDisplay( get );
   GuiApplyKey( get, K_SPACE, NULL, 0, NULL, NIL, NIL, NIL, NULL );
   xBool checked = CheckBoxGetBuffer( checkBox );

   GetFree( get );
   return checked ? 0 : 1;
}
