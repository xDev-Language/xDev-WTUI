/*
 * $DOC$
 * $NAME$
 * CheckBoxGetSBlock
 *
 * $ONELINER$
 * Return the callback for changes to the checked state
 *
 * $SYNTAX$
 * CheckBoxBlock CheckBoxGetSBlock( const CheckBox *checkBox );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 *
 * $RETURNS$
 * The stored CheckBoxBlock, or NULL if no state callback is set or the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives the check box. Use `CheckBoxGetBuffer()` inside it to read the new checked state.
 *
 * $SEEALSO$
 * CheckBoxSetSBlock, CheckBoxGetBuffer, CheckBoxSelect
 *
 * $DOCEND$
 */
