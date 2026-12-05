/*
 * $DOC$
 * $NAME$
 * RadioButtoSetCapRow
 *
 * $ONELINER$
 * Set the screen row of the caption
 *
 * $SYNTAX$
 * xBool           RadioButtoSetCapRow( RadioButto *radioButto, int capRow );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `capRow`     - the screen row of the caption.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The caption and button use independent coordinates. The setter stores the supplied value directly. Call `RadioButtoDisplay()` to draw at the updated position.
 *
 * $SEEALSO$
 * RadioButtoGetCapRow, RadioButtoSetCapCol, RadioButtoDisplay
 *
 * $DOCEND$
 */
