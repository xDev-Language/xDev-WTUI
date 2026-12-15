/*
 * $DOC$
 * $NAME$
 * ListBoxGetColdBox
 *
 * $ONELINER$
 * Return the frame characters used when the list box is unfocused
 *
 * $SYNTAX$
 * const char  *ListBoxGetColdBox( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * The stored UTF-8 frame string, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * An empty string makes display use the focused frame if available. The pointer belongs to the list and stays valid until this frame string is replaced or the list is freed.
 *
 * $SEEALSO$
 * ListBoxSetColdBox, ListBoxGetHotBox
 *
 * $DOCEND$
 */
