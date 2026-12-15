/*
 * $DOC$
 * $NAME$
 * ScrollBarDisplay
 *
 * $ONELINER$
 * Draw the full scroll bar and its thumb
 *
 * $SYNTAX$
 * xBool          ScrollBarDisplay( ScrollBar *scrollBar );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * This recalculates the track length and thumb position, paints the track with the first color, then draws both arrows and the thumb with the second color. Use it for the initial display and after changes to geometry, style or colors.
 *
 * A track shorter than two cells or an item total below two makes the call return `T` without drawing. The stored thumb position is retained in that case.
 *
 * $SEEALSO$
 * ScrollBarUpdate, ScrollBarGetBarLength, ScrollBarGetThumbPos, ScrollBarSetColorSpec, ScrollBarSetStyle
 *
 * $DOCEND$
 */
