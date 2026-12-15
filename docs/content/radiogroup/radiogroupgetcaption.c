/*
 * $DOC$
 * $NAME$
 * RadioGroupGetCaption
 *
 * $ONELINER$
 * Return the caption of the radio group
 *
 * $SYNTAX$
 * const char     *RadioGroupGetCaption( const RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * The stored caption, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The text retains the `&` accelerator marker and may be empty. The pointer belongs to the group and stays valid until the caption is replaced or the group is freed.
 *
 * $SEEALSO$
 * RadioGroupSetCaption, RadioGroupDisplay, RadioGroupHitTest
 *
 * $DOCEND$
 */
