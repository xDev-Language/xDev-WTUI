/*
 * $DOC$
 * $NAME$
 * ScrollBarSetOrient
 *
 * $ONELINER$
 * Set the scroll bar orientation
 *
 * $SYNTAX$
 * xBool          ScrollBarSetOrient( ScrollBar *scrollBar, int orient );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 * `orient`    - `SCROLL_VERTICAL` or `SCROLL_HORIZONTAL`. `NIL` is invalid.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or orient is invalid.
 *
 * $DESCRIPTION$
 * The bar interprets the same coordinates on the new axes and keeps its current style string. Call `ScrollBarSetStyle( scrollBar, NULL )` to load the default characters for the new orientation. Call `ScrollBarDisplay()` to draw the complete bar.
 *
 * $SEEALSO$
 * ScrollBarGetOrient, ScrollBarSetStyle, ScrollBarSetOffset, ScrollBarDisplay
 *
 * $DOCEND$
 */
