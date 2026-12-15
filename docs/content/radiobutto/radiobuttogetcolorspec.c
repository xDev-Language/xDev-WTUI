/*
 * $DOC$
 * $NAME$
 * RadioButtoGetColorSpec
 *
 * $ONELINER$
 * Return the color specification of the radio button
 *
 * $SYNTAX$
 * const char     *RadioButtoGetColorSpec( const RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 *
 * $RETURNS$
 * The stored color specification, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The pointer belongs to the button and stays valid until the color specification is replaced or the button is freed.
 *
 * $SEEALSO$
 * RadioButtoSetColorSpec, RadioButtoDisplay
 *
 * $DOCEND$
 */
