/*
 * $DOC$
 * $NAME$
 * CheckBoxGetFBlock
 *
 * $ONELINER$
 * Return the callback for input focus changes
 *
 * $SYNTAX$
 * CheckBoxBlock CheckBoxGetFBlock( const CheckBox *checkBox );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 *
 * $RETURNS$
 * The stored CheckBoxBlock, or NULL if no focus callback is set or the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives the check box. Use `CheckBoxGetHasFocus()` inside it to read the new focus state.
 *
 * $SEEALSO$
 * CheckBoxSetFBlock, CheckBoxGetHasFocus, CheckBoxSetFocus, CheckBoxKillFocus
 *
 * $DOCEND$
 */
