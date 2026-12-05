/*
 * $DOC$
 * $NAME$
 * RadioGroupGetHotBox
 *
 * $ONELINER$
 * Return the frame characters used when the radio group has focus
 *
 * $SYNTAX$
 * const char     *RadioGroupGetHotBox( const RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * The stored UTF-8 frame string, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * An empty string makes display use the unfocused frame if supplied. The pointer belongs to the group and stays valid until this frame string is replaced or the group is freed.
 *
 * $SEEALSO$
 * RadioGroupSetHotBox, RadioGroupGetColdBox, RadioGroupDisplay
 *
 * $DOCEND$
 */
