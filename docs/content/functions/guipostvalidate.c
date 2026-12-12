/*
 * $DOC$
 * $NAME$
 * GuiPostValidate
 *
 * $ONELINER$
 * Validate a Get with an attached control when leaving the field
 *
 * $SYNTAX$
 * xBool GuiPostValidate( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get being left.
 *
 * $RETURNS$
 * T when the Get may be left, including an Escape exit or a NULL Get. F when validation keeps focus on the field.
 *
 * $DESCRIPTION$
 * The current control value is written to the variable before the VALID callback runs. If the callback is present, the control is refreshed from the variable afterward. For a Get without a control, the function calls `GetPostValidate()`.
 *
 * $SEEALSO$
 * GuiPreValidate, GuiReader, GetPostValidate, GetSetPostBlock, ReadUpdated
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

   CheckBoxSelect( checkBox, T );
   xBool accepted = GuiPostValidate( get );

   GetFree( get );
   return accepted && enabled ? 0 : 1;
}
