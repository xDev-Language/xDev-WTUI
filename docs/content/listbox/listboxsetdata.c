/*
 * $DOC$
 * $NAME$
 * ListBoxSetData
 *
 * $ONELINER$
 * Replace or clear the data string of a list item
 *
 * $SYNTAX$
 * xBool        ListBoxSetData( ListBox *listBox, int position, const char *data );
 *
 * $ARGUMENTS$
 * `listBox`  - the list box.
 * `position` - the one-based position of an existing item.
 * `data`     - the associated string to copy, or `NULL` to clear the data.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or position is outside the item list.
 *
 * $DESCRIPTION$
 * The list copies the supplied data before releasing its previous copy. The item text is managed by `ListBoxSetText()`.
 *
 * $SEEALSO$
 * ListBoxGetData, ListBoxSetItem, ListBoxSetText
 *
 * $DOCEND$
 */
