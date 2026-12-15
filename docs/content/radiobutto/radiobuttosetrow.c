/*
 * $DOC$
 * $NAME$
 * RadioButtoSetRow
 *
 * $ONELINER$
 * Set the screen row of the button
 *
 * $SYNTAX$
 * xBool           RadioButtoSetRow( RadioButto *radioButto, int row );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `row`        - the screen row of the button.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The button and caption use independent coordinates. The setter stores the supplied value directly. Call `RadioButtoDisplay()` to draw at the updated position.
 *
 * $SEEALSO$
 * RadioButtoGetRow, RadioButtoSetCol, RadioButtoDisplay
 *
 * $DOCEND$
 */
