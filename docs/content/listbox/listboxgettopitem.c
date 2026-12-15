/*
 * $DOC$
 * $NAME$
 * ListBoxGetTopItem
 *
 * $ONELINER$
 * Return the position of the first item in the list viewport
 *
 * $SYNTAX$
 * int          ListBoxGetTopItem( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * The stored one-based position of the first item, or 0 if the list is empty or the object is NULL.
 *
 * $DESCRIPTION$
 * This is the item position used when the item area is drawn. Use `ListBoxGetBuffer()` to read the selected position.
 *
 * $SEEALSO$
 * ListBoxSetTopItem, ListBoxGetBuffer, ListBoxGetVScroll
 *
 * $DOCEND$
 */
