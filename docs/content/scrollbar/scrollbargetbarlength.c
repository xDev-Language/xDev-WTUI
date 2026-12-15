/*
 * $DOC$
 * $NAME$
 * ScrollBarGetBarLength
 *
 * $ONELINER$
 * Return the length of the track between the arrows
 *
 * $SYNTAX$
 * int            ScrollBarGetBarLength( const ScrollBar *scrollBar );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 *
 * $RETURNS$
 * The stored value of end - start - 1, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * Changing either endpoint recalculates the length immediately. A length below two cells suppresses drawing.
 *
 * $SEEALSO$
 * ScrollBarGetStart, ScrollBarGetEnd, ScrollBarDisplay, ScrollBarGetThumbPos
 *
 * $DOCEND$
 */
