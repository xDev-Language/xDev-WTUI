/*
 * $DOC$
 * $NAME$
 * ScrollBarGetOrient
 *
 * $ONELINER$
 * Return the orientation of the scroll bar
 *
 * $SYNTAX$
 * int            ScrollBarGetOrient( const ScrollBar *scrollBar );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 *
 * $RETURNS$
 * SCROLL_VERTICAL or SCROLL_HORIZONTAL, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * The orientation determines which screen axis uses `start` and `end` and which one uses `offset`.
 *
 * $SEEALSO$
 * ScrollBarSetOrient, ScrollBarGetStart, ScrollBarGetEnd, ScrollBarGetOffset
 *
 * $DOCEND$
 */
