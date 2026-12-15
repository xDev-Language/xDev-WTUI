/*
 * $DOC$
 * $NAME$
 * ScrollBarGetCurrent
 *
 * $ONELINER$
 * Return the stored item position of the scroll bar
 *
 * $SYNTAX$
 * int            ScrollBarGetCurrent( const ScrollBar *scrollBar );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 *
 * $RETURNS$
 * The stored current item, or 0 if the object is NULL.
 *
 * $DESCRIPTION$
 * The item index starts at `1`. Use `ScrollBarGetThumbPos()` to read the stored screen-cell offset of the thumb.
 *
 * $SEEALSO$
 * ScrollBarSetCurrent, ScrollBarGetTotal, ScrollBarGetThumbPos
 *
 * $DOCEND$
 */
