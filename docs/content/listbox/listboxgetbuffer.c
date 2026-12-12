/*
 * $DOC$
 * $NAME$
 * ListBoxGetBuffer
 *
 * $ONELINER$
 * Return the position of the selected list item
 *
 * $SYNTAX$
 * int          ListBoxGetBuffer( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * The one-based position of the selected item, or 0 if no item is selected or the object is NULL.
 *
 * $DESCRIPTION$
 * Use `ListBoxSelect()` to select an item by position and `ListBoxGetTopItem()` to read the first item in the visible list.
 *
 * $SEEALSO$
 * ListBoxSelect, ListBoxGetItem, ListBoxGetTopItem, ListBoxGetItemCount, ListBoxSetSBlock
 *
 * $DOCEND$
 */
