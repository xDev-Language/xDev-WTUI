/*
 * $DOC$
 * $NAME$
 * RadioButtoHitTest
 *
 * $ONELINER$
 * Identify the radio button or caption at a screen position
 *
 * $SYNTAX$
 * int             RadioButtoHitTest( RadioButto *radioButto, int row, int col );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `row`        - the screen row to test.
 * `col`        - the screen column to test.
 *
 * $RETURNS$
 * HTCLIENT on one of the three button cells, HTCAPTION on the caption, or HTNOWHERE elsewhere or if the object is NULL.
 *
 * $DESCRIPTION$
 * The button takes priority when the two regions overlap. The caption region uses its displayed character count and omits the accelerator marker. An empty caption has no hit region.
 *
 * $SEEALSO$
 * RadioButtoDisplay, RadioButtoSelect, RadioButtoSetCaption
 *
 * $DOCEND$
 */
