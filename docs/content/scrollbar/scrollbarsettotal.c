/*
 * $DOC$
 * $NAME$
 * ScrollBarSetTotal
 *
 * $ONELINER$
 * Set the item count used to position the thumb
 *
 * $SYNTAX$
 * xBool          ScrollBarSetTotal( ScrollBar *scrollBar, int total );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 * `total`     - the number of items to store.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the count directly. Call `ScrollBarUpdate()` or `ScrollBarDisplay()` to recalculate the thumb position. A count below `2` suppresses drawing and leaves the stored thumb position in place.
 *
 * $SEEALSO$
 * ScrollBarGetTotal, ScrollBarSetCurrent, ScrollBarGetThumbPos, ScrollBarDisplay
 *
 * $DOCEND$
 */
