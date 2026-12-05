/*
 * $DOC$
 * $NAME$
 * CheckBoxSetSBlock
 *
 * $ONELINER$
 * Set the callback for changes to the checked state
 *
 * $SYNTAX$
 * xBool         CheckBoxSetSBlock( CheckBox *checkBox, CheckBoxBlock sBlock );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `sBlock`   - a C function that receives the check box when its checked state changes, or `NULL` to clear the callback.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives a `CheckBox *` so it can read the new checked state with `CheckBoxGetBuffer()` and retrieve application data with `CheckBoxGetCargo()`. The xBase block takes no implicit arguments.
 *
 * $SEEALSO$
 * CheckBoxGetSBlock, CheckBoxSelect, CheckBoxGetBuffer, CheckBoxGetCargo
 *
 * $DOCEND$
 */
