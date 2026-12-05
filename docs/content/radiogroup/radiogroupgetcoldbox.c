/*
 * $DOC$
 * $NAME$
 * RadioGroupGetColdBox
 *
 * $ONELINER$
 * Return the frame characters for an unfocused radio group
 *
 * $SYNTAX$
 * const char     *RadioGroupGetColdBox( const RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * The stored UTF-8 frame string, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * An empty string makes display use the focused frame if supplied. The pointer belongs to the group and stays valid until this frame string is replaced or the group is freed.
 *
 * $SEEALSO$
 * RadioGroupSetColdBox, RadioGroupGetHotBox, RadioGroupDisplay
 *
 * $DOCEND$
 */
