/*
 * $DOC$
 * $NAME$
 * ListBoxGetSBlock
 *
 * $ONELINER$
 * Return the callback for changes to the selected item
 *
 * $SYNTAX$
 * ListBoxBlock ListBoxGetSBlock( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * The stored ListBoxBlock, or NULL if no selection callback is set or the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives the list. Use `ListBoxGetBuffer()` inside it to read the new selection.
 *
 * $SEEALSO$
 * ListBoxSetSBlock, ListBoxGetBuffer
 *
 * $DOCEND$
 */
