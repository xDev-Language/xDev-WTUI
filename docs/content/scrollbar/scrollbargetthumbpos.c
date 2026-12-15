/*
 * $DOC$
 * $NAME$
 * ScrollBarGetThumbPos
 *
 * $ONELINER$
 * Return the stored position of the thumb within the track
 *
 * $SYNTAX$
 * int            ScrollBarGetThumbPos( const ScrollBar *scrollBar );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 *
 * $RETURNS$
 * The stored one-based thumb position, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * The thumb's screen coordinate along the bar is `start + thumbPos`. The stored value starts at `1` and is recalculated by `ScrollBarDisplay()` and `ScrollBarUpdate()` when the track length and item total are at least `2`.
 *
 * $SEEALSO$
 * ScrollBarGetStart, ScrollBarGetBarLength, ScrollBarUpdate, ScrollBarDisplay
 *
 * $DOCEND$
 */
