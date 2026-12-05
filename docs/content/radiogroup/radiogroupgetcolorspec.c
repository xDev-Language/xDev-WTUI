/*
 * $DOC$
 * $NAME$
 * RadioGroupGetColorSpec
 *
 * $ONELINER$
 * Return the color specification of the radio group
 *
 * $SYNTAX$
 * const char     *RadioGroupGetColorSpec( const RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * The stored color specification, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The pointer belongs to the group and stays valid until the color specification is replaced or the group is freed.
 *
 * $SEEALSO$
 * RadioGroupSetColorSpec, RadioGroupSetColor, RadioGroupDisplay
 *
 * $DOCEND$
 */
