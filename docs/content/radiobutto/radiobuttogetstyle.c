/*
 * $DOC$
 * $NAME$
 * RadioButtoGetStyle
 *
 * $ONELINER$
 * Return the four characters used to draw the radio button
 *
 * $SYNTAX$
 * const char     *RadioButtoGetStyle( const RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 *
 * $RETURNS$
 * The stored four-character UTF-8 string, or NULL if the object is NULL.
 *
 * $DESCRIPTION$
 * The characters are the left delimiter, selected mark, unselected mark and right delimiter, in that order. The pointer belongs to the button and stays valid until the style is replaced or the button is freed.
 *
 * $SEEALSO$
 * RadioButtoSetStyle, RadioButtoDisplay
 *
 * $DOCEND$
 */
