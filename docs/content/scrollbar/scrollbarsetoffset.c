/*
 * $DOC$
 * $NAME$
 * ScrollBarSetOffset
 *
 * $ONELINER$
 * Set the fixed screen column or row of the scroll bar
 *
 * $SYNTAX$
 * xBool          ScrollBarSetOffset( ScrollBar *scrollBar, int offset );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 * `offset`    - the column for a vertical bar or the row for a horizontal bar.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The value locates the entire bar across its direction of travel. Call `ScrollBarDisplay()` to draw it at the updated coordinates.
 *
 * $SEEALSO$
 * ScrollBarGetOffset, ScrollBarSetOrient, ScrollBarDisplay
 *
 * $DOCEND$
 */
