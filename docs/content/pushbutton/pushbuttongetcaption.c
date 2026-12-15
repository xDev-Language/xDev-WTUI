/*
 * $DOC$
 * $NAME$
 * PushButtonGetCaption
 *
 * $ONELINER$
 * Return the caption of the button
 *
 * $SYNTAX$
 * const char     *PushButtonGetCaption( const PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $RETURNS$
 * The stored caption, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The text retains the `&` accelerator marker and may be empty. The pointer belongs to the button and stays valid until the caption is replaced or the button is freed.
 *
 * $SEEALSO$
 * PushButtonSetCaption, PushButtonDisplay, PushButtonHitTest
 *
 * $DOCEND$
 */
