/*
 * $DOC$
 * $NAME$
 * ScrollBarSetEnd
 *
 * $ONELINER$
 * Set the screen position of the next arrow
 *
 * $SYNTAX$
 * xBool          ScrollBarSetEnd( ScrollBar *scrollBar, int end );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 * `end`       - the bottommost row for a vertical bar or the rightmost column for a horizontal bar.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This recalculates the track length as `end - start - 1`. Call `ScrollBarDisplay()` to recalculate the thumb position and draw the bar at the updated coordinates.
 *
 * $SEEALSO$
 * ScrollBarGetEnd, ScrollBarSetStart, ScrollBarGetBarLength, ScrollBarDisplay
 *
 * $DOCEND$
 */
