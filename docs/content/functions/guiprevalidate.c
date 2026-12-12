/*
 * $DOC$
 * $NAME$
 * GuiPreValidate
 *
 * $ONELINER$
 * Check whether a Get with an attached control can receive focus
 *
 * $SYNTAX$
 * xBool GuiPreValidate( Get *get );
 *
 * $ARGUMENTS$
 * `get` - the Get about to receive focus.
 *
 * $RETURNS$
 * T if the Get may be entered, or F if the WHEN callback refuses, the READ is ending, or `get` is NULL.
 *
 * $DESCRIPTION$
 * Runs the WHEN callback if one is set and redraws the Get after that callback. The exit state becomes `GE_NOEXIT` when entry is accepted, `GE_WHEN` when the callback refuses, or `GE_ESCAPE` when the READ is ending. The same validation applies to an ordinary Get without a control.
 *
 * $SEEALSO$
 * GuiPostValidate, GuiReader, GetPreValidate, GetSetPreBlock, GetGetExitState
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

   xBool canEnter = GuiPreValidate( get );

   if( canEnter )
      GetDisplay( get );

   GetFree( get );
   return canEnter ? 0 : 1;
}
