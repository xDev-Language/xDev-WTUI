/*
 * $DOC$
 * $NAME$
 * ScrollBarSetCurrent
 *
 * $ONELINER$
 * Set the item position to indicate with the thumb
 *
 * $SYNTAX$
 * xBool          ScrollBarSetCurrent( ScrollBar *scrollBar, int current );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 * `current`   - the item position to store, normally from `1` through the total number of items.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The setter stores the value directly. `ScrollBarUpdate()` or `ScrollBarDisplay()` later calculates the thumb position and limits it to the track.
 *
 * $SEEALSO$
 * ScrollBarGetCurrent, ScrollBarSetTotal, ScrollBarUpdate, ScrollBarDisplay
 *
 * $DOCEND$
 */
