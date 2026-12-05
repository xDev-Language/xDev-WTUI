/*
 * $DOC$
 * $NAME$
 * PushButtonSetMessage
 *
 * $ONELINER$
 * Set the help text stored on the button
 *
 * $SYNTAX$
 * xBool           PushButtonSetMessage( PushButton *pushButton, const char *message );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 * `message`    - the text to copy, or `NULL` for an empty string.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The message is intended for a message line while the button has focus. A standalone application can read it with `PushButtonGetMessage()` and draw it as part of its input loop.
 *
 * $SEEALSO$
 * PushButtonGetMessage, PushButtonSetFBlock
 *
 * $DOCEND$
 */
