/*
 * $DOC$
 * $NAME$
 * ScrollBarHitTest
 *
 * $ONELINER$
 * Identify the part of the scroll bar at a screen position
 *
 * $SYNTAX$
 * int            ScrollBarHitTest( const ScrollBar *scrollBar, int row, int col );
 *
 * $ARGUMENTS$
 * `scrollBar` - the scroll bar.
 * `row`       - the screen row to test.
 * `col`       - the screen column to test.
 *
 * $RETURNS$
 * HTSCROLLUNITDEC on the previous arrow, HTSCROLLUNITINC on the next arrow, HTSCROLLTHUMBDRAG on the thumb, HTSCROLLBLOCKDEC on the track before the thumb, HTSCROLLBLOCKINC on the track after it, or HTNOWHERE outside the bar or if the object is NULL.
 *
 * $DESCRIPTION$
 * The test uses the stored orientation, coordinates and thumb position. The application can use the result to choose an input action, then update the current item and move the thumb.
 *
 * $SEEALSO$
 * ScrollBarGetThumbPos, ScrollBarSetCurrent, ScrollBarUpdate, ScrollBarDisplay
 *
 * $DOCEND$
 */
