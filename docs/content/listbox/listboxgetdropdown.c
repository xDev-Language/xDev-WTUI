/*
 * $DOC$
 * $NAME$
 * ListBoxGetDropDown
 *
 * $ONELINER$
 * Return T when the list box uses drop-down mode
 *
 * $SYNTAX$
 * xBool        ListBoxGetDropDown( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * T for a drop-down list, or F for an always-open list or a NULL object.
 *
 * $DESCRIPTION$
 * The mode is set at construction. Use `ListBoxGetIsOpen()` to check whether the item area of a drop-down is currently open.
 *
 * $SEEALSO$
 * ListBoxNew, ListBoxGetIsOpen
 *
 * $DOCEND$
 */
