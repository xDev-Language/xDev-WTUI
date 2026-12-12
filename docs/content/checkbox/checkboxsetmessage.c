/*
 * $DOC$
 * $NAME$
 * CheckBoxSetMessage
 *
 * $ONELINER$
 * Set the help text stored on the check box
 *
 * $SYNTAX$
 * xBool         CheckBoxSetMessage( CheckBox *checkBox, const char *message );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 * `message`  - the text to copy, or `NULL` for an empty string.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The message is intended for a message line while the control has focus. A standalone application can read it with `CheckBoxGetMessage()` and draw it as part of its input loop.
 *
 * $SEEALSO$
 * CheckBoxGetMessage, CheckBoxSetFBlock
 *
 * $DOCEND$
 */
