/*
 * $DOC$
 * $NAME$
 * PushButtonGetColorSpec
 *
 * $ONELINER$
 * Return the color specification of the button
 *
 * $SYNTAX$
 * const char     *PushButtonGetColorSpec( const PushButton *pushButton );
 *
 * $ARGUMENTS$
 * `pushButton` - the push button.
 *
 * $RETURNS$
 * The stored color specification, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The pointer belongs to the button and stays valid until the color specification is replaced or the button is freed.
 *
 * $SEEALSO$
 * PushButtonSetColorSpec, PushButtonDisplay
 *
 * $DOCEND$
 */
