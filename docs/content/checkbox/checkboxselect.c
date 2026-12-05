/*
 * $DOC$
 * $NAME$
 * CheckBoxSelect
 *
 * $ONELINER$
 * Set or toggle the checked state
 *
 * $SYNTAX$
 * xBool         CheckBoxSelect( CheckBox *checkBox, int newState );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `newState` - use `T` to check, `F` to uncheck or `NIL` to toggle. Other nonzero values are treated as `T`.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * When the state changes, the check box redraws itself and then calls the state callback if set. The callback can read the new state with `CheckBoxGetBuffer()`. Selecting the current state also succeeds.
 *
 * $SEEALSO$
 * CheckBoxGetBuffer, CheckBoxSetSBlock, CheckBoxDisplay
 *
 * $DOCEND$
 */
