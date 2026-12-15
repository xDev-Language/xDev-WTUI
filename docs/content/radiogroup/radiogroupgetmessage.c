/*
 * $DOC$
 * $NAME$
 * RadioGroupGetMessage
 *
 * $ONELINER$
 * Return the help text stored on the radio group
 *
 * $SYNTAX$
 * const char     *RadioGroupGetMessage( const RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * The stored message, or NULL if the object is NULL. An unset message is an empty string.
 *
 * $DESCRIPTION$
 * The pointer belongs to the group and stays valid until the message is replaced or the group is freed.
 *
 * $SEEALSO$
 * RadioGroupSetMessage, RadioGroupGetHasFocus
 *
 * $DOCEND$
 */
