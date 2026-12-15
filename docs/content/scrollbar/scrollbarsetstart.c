/*
 * $DOC$
 * $NAME$
 * ScrollBarSetStart
 *
 * $ONELINER$
 * Set the screen position of the previous arrow
 *
 * $SYNTAX$
 * xBool          ScrollBarSetStart( ScrollBar *scrollBar, int start );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 * `start`     - the topmost row for a vertical bar or the leftmost column for a horizontal bar.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This recalculates the track length as `end - start - 1`. Call `ScrollBarDisplay()` to recalculate the thumb position and draw the bar at the updated coordinates.
 *
 * $SEEALSO$
 * ScrollBarGetStart, ScrollBarSetEnd, ScrollBarGetBarLength, ScrollBarDisplay
 *
 * $DOCEND$
 */
