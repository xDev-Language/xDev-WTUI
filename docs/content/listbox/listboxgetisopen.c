/*
 * $DOC$
 * $NAME$
 * ListBoxGetIsOpen
 *
 * $ONELINER$
 * Return T when the item area of the list box is open
 *
 * $SYNTAX$
 * xBool        ListBoxGetIsOpen( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * T for an open list, or F for a closed drop-down list or a NULL object.
 *
 * $DESCRIPTION$
 * An always-open list returns `T`. A drop-down starts closed. Use `ListBoxOpen()` and `ListBoxClose()` to change its open state. The drop-down's current-choice row can be drawn while the item area is closed.
 *
 * $SEEALSO$
 * ListBoxNew, ListBoxGetDropDown, ListBoxOpen, ListBoxClose
 *
 * $DOCEND$
 */
