/*
 * $DOC$
 * $NAME$
 * ListBoxSetFBlock
 *
 * $ONELINER$
 * Set the callback for list box focus changes
 *
 * $SYNTAX$
 * xBool        ListBoxSetFBlock( ListBox *listBox, ListBoxBlock fBlock );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `fBlock`  - a C function that receives the list when it gains or loses focus, or `NULL` to clear the callback.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives a `ListBox *` so it can read the new focus state with `ListBoxGetHasFocus()` and retrieve application data with `ListBoxGetCargo()`. The xBase block takes no implicit arguments.
 *
 * $SEEALSO$
 * ListBoxGetFBlock, ListBoxGetHasFocus, ListBoxGetCargo, ListBoxSetFocus, ListBoxKillFocus
 *
 * $DOCEND$
 */
