/*
 * $DOC$
 * $NAME$
 * ScrollBarSetStyle
 *
 * $ONELINER$
 * Set the characters used to draw the scroll bar
 *
 * $SYNTAX$
 * xBool          ScrollBarSetStyle( ScrollBar *scrollBar, const char *style );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 * `style`     - a four-character UTF-8 string to copy, or `NULL` to restore `"↑░▓↓"` for a vertical bar or `"←░▓→"` for a horizontal bar.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or a supplied style contains fewer or more than four characters.
 *
 * $DESCRIPTION$
 * The characters give the previous arrow, track, thumb and next arrow, in that order. Call `ScrollBarDisplay()` to draw the complete bar with the new style.
 *
 * $SEEALSO$
 * ScrollBarGetStyle, ScrollBarSetOrient, ScrollBarDisplay
 *
 * $DOCEND$
 */
