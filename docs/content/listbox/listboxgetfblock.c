/*
 * $DOC$
 * $NAME$
 * ListBoxGetFBlock
 *
 * $ONELINER$
 * Return the callback for list box focus changes
 *
 * $SYNTAX$
 * ListBoxBlock ListBoxGetFBlock( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * The stored ListBoxBlock, or NULL if no focus callback is set or the object is NULL.
 *
 * $DESCRIPTION$
 * The callback receives the list. Use `ListBoxGetHasFocus()` inside it to read the new focus state.
 *
 * $SEEALSO$
 * ListBoxSetFBlock, ListBoxGetHasFocus
 *
 * $DOCEND$
 */
