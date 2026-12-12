/*
 * $DOC$
 * $NAME$
 * ButtonBarHitTest
 *
 * $ONELINER$
 * Find the button bar slot at a screen position
 *
 * $SYNTAX$
 * int         ButtonBarHitTest( const ButtonBar *buttonBar, int row, int col );
 *
 * $ARGUMENTS$
 * `buttonBar` - the button bar.
 * `row`       - the screen row to test.
 * `col`       - the screen column to test.
 *
 * $RETURNS$
 * The one-based item position, or HTNOWHERE if the bar is empty, the coordinates are outside its last-row span or the object is NULL.
 *
 * $DESCRIPTION$
 * The test uses the current screen dimensions and the same slot widths as drawing. A disabled item or separator still has a slot. Use `ButtonBarApplyKey()` to dispatch clicks on selectable buttons.
 *
 * $SEEALSO$
 * ButtonBarDisplay, ButtonBarApplyKey, ButtonBarGetItem, ButtonBarGetCurrent
 *
 * $DOCEND$
 */
