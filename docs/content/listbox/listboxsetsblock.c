/*
 * $DOC$
 * $NAME$
 * ListBoxSetSBlock
 *
 * $ONELINER$
 * Set the callback for changes to the selected item
 *
 * $SYNTAX$
 * xBool        ListBoxSetSBlock( ListBox *listBox, ListBoxBlock sBlock );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `sBlock`  - a C function that receives the list after a selection change, or `NULL` to clear the callback.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * `ListBoxSelect()`, `ListBoxNextItem()` and `ListBoxPrevItem()` run the callback after a new selection is drawn. It receives a `ListBox *` so it can read the new position with `ListBoxGetBuffer()` and retrieve application data with `ListBoxGetCargo()`. The xBase block takes no implicit arguments.
 *
 * $SEEALSO$
 * ListBoxGetSBlock, ListBoxGetBuffer, ListBoxGetCargo, ListBoxSelect, ListBoxNextItem, ListBoxPrevItem
 *
 * $DOCEND$
 */
