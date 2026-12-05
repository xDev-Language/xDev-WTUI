/*
 * $DOC$
 * $NAME$
 * CheckBoxGetMessage
 *
 * $ONELINER$
 * Return the help text stored on the check box
 *
 * $SYNTAX$
 * const char   *CheckBoxGetMessage( const CheckBox *checkBox );
 *
 * $ARGUMENTS$
 * `checkBox` - the check box.
 *
 * $RETURNS$
 * The stored message, or NULL if the object is NULL. An unset message is an empty string.
 *
 * $DESCRIPTION$
 * The pointer belongs to the check box and stays valid until the message is replaced or the check box is freed.
 *
 * $SEEALSO$
 * CheckBoxSetMessage, CheckBoxGetHasFocus
 *
 * $DOCEND$
 */
