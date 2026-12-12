/*
 * $DOC$
 * $NAME$
 * RadioGroupSetMessage
 *
 * $ONELINER$
 * Set the help text stored on the radio group
 *
 * $SYNTAX$
 * xBool           RadioGroupSetMessage( RadioGroup *radioGroup, const char *message );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `message`    - the text to copy, or `NULL` for an empty string.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The message is intended for a message line while the group has focus. A standalone application can read it with `RadioGroupGetMessage()` and draw it as part of its input loop.
 *
 * $SEEALSO$
 * RadioGroupGetMessage, RadioGroupSetFBlock
 *
 * $DOCEND$
 */
