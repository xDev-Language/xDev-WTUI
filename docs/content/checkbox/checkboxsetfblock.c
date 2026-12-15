/*
 * $DOC$
 * $NAME$
 * CheckBoxSetFBlock
 *
 * $ONELINER$
 * Set the callback for input focus changes
 *
 * $SYNTAX$
 * xBool         CheckBoxSetFBlock( CheckBox *checkBox, CheckBoxBlock fBlock );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `fBlock`   - a C function that receives the check box when it gains or loses focus, or `NULL` to clear the callback.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives a `CheckBox *` so it can read the control's new focus state with `CheckBoxGetHasFocus()` and retrieve application data with `CheckBoxGetCargo()`. The xBase block takes no implicit arguments.
 *
 * $SEEALSO$
 * CheckBoxGetFBlock, CheckBoxSetFocus, CheckBoxKillFocus, CheckBoxGetCargo
 *
 * $DOCEND$
 */
