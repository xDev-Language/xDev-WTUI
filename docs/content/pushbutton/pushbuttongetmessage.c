/*
 * $DOC$
 * $NAME$
 * PushButtonGetMessage
 *
 * $ONELINER$
 * Return the help text stored on the button
 *
 * $SYNTAX$
 * const char     *PushButtonGetMessage( const PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $RETURNS$
 * The stored message, or NULL if the object is NULL. An unset message is an empty string.
 *
 * $DESCRIPTION$
 * The pointer belongs to the button and stays valid until the message is replaced or the button is freed.
 *
 * $SEEALSO$
 * PushButtonSetMessage, PushButtonGetHasFocus
 *
 * $DOCEND$
 */
