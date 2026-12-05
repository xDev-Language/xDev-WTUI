/*
 * $DOC$
 * $NAME$
 * RadioButtoSetCapCol
 *
 * $ONELINER$
 * Set the screen column of the caption
 *
 * $SYNTAX$
 * xBool           RadioButtoSetCapCol( RadioButto *radioButto, int capCol );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `capCol`     - the screen column of the caption.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The caption and button use independent coordinates. The setter stores the supplied value directly. Call `RadioButtoDisplay()` to draw at the updated position.
 *
 * $SEEALSO$
 * RadioButtoGetCapCol, RadioButtoSetCapRow, RadioButtoDisplay
 *
 * $DOCEND$
 */
