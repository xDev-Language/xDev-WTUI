/*
 * $DOC$
 * $NAME$
 * GuiReader
 *
 * $ONELINER$
 * Read a Get with an attached control using the keyboard and mouse
 *
 * $SYNTAX$
 * void GuiReader( Get *get, Get *getList[], int count, TopBarMenu *menu, int msgRow, int msgLeft, int msgRight, const char *msgColor );
 *
 * $ARGUMENTS$
 * `get`      - the Get to read.
 * `getList`  - the array of Get objects for the READ, or `NULL` when handling one Get on its own.
 * `count`    - the number of Get objects in `getList`.
 * `menu`     - the READ’s top bar menu, or `NULL` for none.
 * `msgRow`   - the screen row for messages. See `ReadModal()`.
 * `msgLeft`  - the left column of the message row. See `ReadModal()`.
 * `msgRight` - the right column of the message row. See `ReadModal()`.
 * `msgColor` - the message color, or `NULL` for the current color. See `ReadModal()`.
 *
 * $RETURNS$
 * No return value.
 *
 * $DESCRIPTION$
 * The reader checks whether the Get may be entered, loads the variable into the control, and gives the control focus. It dispatches input with `GuiApplyKey()` and keeps editing if `GuiPostValidate()` refuses to leave the field. `ReadModal()` selects `GuiReader()` for Gets with a control and no custom reader. For an ordinary Get, `GuiReader()` calls `GetReader()`.
 *
 * $SEEALSO$
 * GuiApplyKey, GuiPreValidate, GuiPostValidate, GetReader, ReadModal
 *
 * $DOCEND$
 */

#include "xdev-wtui.h"
#include "xdev-classes.h"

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

   Get *fields[] = { get };
   GetDisplay( get );
   GuiReader( get, fields, 1, NULL, NIL, NIL, NIL, NULL );

   GetFree( get );
   return 0;
}
