/*
 * $DOC$
 * $NAME$
 * CheckBoxSetFocus
 *
 * $ONELINER$
 * Give input focus to the check box
 *
 * $SYNTAX$
 * xBool         CheckBoxSetFocus( CheckBox *checkBox );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * On gaining focus, the check box saves the cursor shape, hides the cursor, sets the focus flag and redraws itself. It then calls the focus callback if set. Repeated calls on a focused check box succeed without a focus transition.
 *
 * $SEEALSO$
 * CheckBoxKillFocus, CheckBoxGetHasFocus, CheckBoxSetFBlock, SetCursor
 *
 * $DOCEND$
 */
