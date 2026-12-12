/*
 * $DOC$
 * $NAME$
 * ButtonBarGetColorSpec
 *
 * $ONELINER$
 * Return the color specification of the button bar
 *
 * $SYNTAX$
 * const char *ButtonBarGetColorSpec( const ButtonBar *buttonBar );
 *
 * $ARGUMENTS$
 * `buttonBar` - the button bar.
 *
 * $RETURNS$
 * The stored color specification, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The pointer belongs to the bar and stays valid until the specification is replaced or the bar is freed.
 *
 * $SEEALSO$
 * ButtonBarSetColorSpec, ButtonBarDisplay
 *
 * $DOCEND$
 */
