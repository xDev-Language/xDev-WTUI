/*
 * $DOC$
 * $NAME$
 * ListBoxGetData
 *
 * $ONELINER$
 * Return the data string associated with a list item
 *
 * $SYNTAX$
 * const char  *ListBoxGetData( const ListBox *listBox, int position );
 *
 * $ARGUMENTS$
 * `listBox`  - the list box.
 * `position` - the one-based position of an existing item.
 *
 * $RETURNS$
 * The stored data string, or NULL if the item has no data, position is outside the item list or the object is NULL.
 *
 * $DESCRIPTION$
 * The list owns the returned string. Its lifetime ends when the data is replaced, the item is removed or the list is freed.
 *
 * $SEEALSO$
 * ListBoxSetData, ListBoxGetItem, ListBoxGetText
 *
 * $DOCEND$
 */
