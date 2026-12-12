/*
 * $DOC$
 * $NAME$
 * ListBoxGetText
 *
 * $ONELINER$
 * Return the display text of a list item
 *
 * $SYNTAX$
 * const char  *ListBoxGetText( const ListBox *listBox, int position );
 *
 * $ARGUMENTS$
 * `listBox`  - the list box.
 * `position` - the one-based position of an existing item.
 *
 * $RETURNS$
 * The stored text, or NULL if position is outside the item list or the object is NULL.
 *
 * $DESCRIPTION$
 * The list owns the returned string. Its lifetime ends when the text is replaced, the item is removed or the list is freed. Use `ListBoxGetBuffer()` to get the selected item's position.
 *
 * $SEEALSO$
 * ListBoxSetText, ListBoxGetItem, ListBoxGetBuffer, ListBoxFindText
 *
 * $DOCEND$
 */
