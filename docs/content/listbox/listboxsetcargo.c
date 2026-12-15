/*
 * $DOC$
 * $NAME$
 * ListBoxSetCargo
 *
 * $ONELINER$
 * Store an application data pointer on the list box
 *
 * $SYNTAX$
 * xBool        ListBoxSetCargo( ListBox *listBox, void *cargo );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `cargo`   - the application data pointer, or `NULL` to clear it.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The application manages the lifetime of the data. A focus or selection callback can retrieve it with `ListBoxGetCargo()`.
 *
 * $SEEALSO$
 * ListBoxGetCargo, ListBoxSetFBlock, ListBoxSetSBlock
 *
 * $DOCEND$
 */
