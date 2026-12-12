/*
 * $DOC$
 * $NAME$
 * ListBoxGetMessage
 *
 * $ONELINER$
 * Return the help text stored on the list box
 *
 * $SYNTAX$
 * const char  *ListBoxGetMessage( const ListBox *listBox );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 *
 * $RETURNS$
 * The stored message, or NULL if the object is NULL. An unset message is an empty string.
 *
 * $DESCRIPTION$
 * The pointer belongs to the list and stays valid until the message is replaced or the list is freed.
 *
 * $SEEALSO$
 * ListBoxSetMessage, ListBoxGetHasFocus
 *
 * $DOCEND$
 */
