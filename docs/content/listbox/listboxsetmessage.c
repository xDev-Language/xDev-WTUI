/*
 * $DOC$
 * $NAME$
 * ListBoxSetMessage
 *
 * $ONELINER$
 * Set the help text stored on the list box
 *
 * $SYNTAX$
 * xBool        ListBoxSetMessage( ListBox *listBox, const char *message );
 *
 * $ARGUMENTS$
 * `listBox` - the list box.
 * `message` - the text to copy, or `NULL` for an empty string.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The message is intended for a message line while the list has focus. A standalone application can read it with `ListBoxGetMessage()` and draw it as part of its input loop.
 *
 * $SEEALSO$
 * ListBoxGetMessage, ListBoxSetFBlock
 *
 * $DOCEND$
 */
