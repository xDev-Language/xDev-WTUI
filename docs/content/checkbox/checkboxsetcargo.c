/*
 * $DOC$
 * $NAME$
 * CheckBoxSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the check box
 *
 * $SYNTAX$
 * xBool         CheckBoxSetCargo( CheckBox *checkBox, void *cargo );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `cargo`    - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The application manages the lifetime of the data. A focus or state callback can retrieve it with `CheckBoxGetCargo()`.
 *
 * $SEEALSO$
 * CheckBoxGetCargo, CheckBoxSetFBlock, CheckBoxSetSBlock
 *
 * $DOCEND$
 */
