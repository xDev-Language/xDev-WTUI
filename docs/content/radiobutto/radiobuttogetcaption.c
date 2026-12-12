/*
 * $DOC$
 * $NAME$
 * RadioButtoGetCaption
 *
 * $ONELINER$
 * Return the caption of the radio button
 *
 * $SYNTAX$
 * const char     *RadioButtoGetCaption( const RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 *
 * $RETURNS$
 * The stored caption, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The text retains the `&` accelerator marker and may be empty. The pointer belongs to the button and stays valid until the caption is replaced or the button is freed.
 *
 * $SEEALSO$
 * RadioButtoSetCaption, RadioButtoIsAccel, RadioButtoDisplay
 *
 * $DOCEND$
 */
