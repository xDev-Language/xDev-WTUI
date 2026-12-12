/*
 * $DOC$
 * $NAME$
 * CheckBoxFree
 *
 * $ONELINER$
 * Release a check box and its stored texts
 *
 * $SYNTAX$
 * void          CheckBoxFree( CheckBox *checkBox );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box to release, or `NULL` to do nothing.
 *
 * $DESCRIPTION$
 * Call `CheckBoxKillFocus()` before releasing a focused check box to restore the saved cursor shape. The application manages the lifetime of the data pointed to by the check box's cargo.
 *
 * $SEEALSO$
 * CheckBoxNew, CheckBoxKillFocus, CheckBoxSetCargo
 *
 * $DOCEND$
 */
