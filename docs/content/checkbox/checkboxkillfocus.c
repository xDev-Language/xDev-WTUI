/*
 * $DOC$
 * $NAME$
 * CheckBoxKillFocus
 *
 * $ONELINER$
 * Remove input focus from the check box
 *
 * $SYNTAX$
 * xBool         CheckBoxKillFocus( CheckBox *checkBox );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * When the check box has focus, this clears the focus flag, calls the focus callback if set, redraws the control and restores the cursor shape saved by `CheckBoxSetFocus()`. Repeated calls on an unfocused check box succeed without a focus transition.
 *
 * $SEEALSO$
 * CheckBoxSetFocus, CheckBoxGetHasFocus, CheckBoxSetFBlock, SetCursor
 *
 * $DOCEND$
 */
