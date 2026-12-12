/*
 * $DOC$
 * $NAME$
 * RadioButtoSetCol
 *
 * $ONELINER$
 * Set the screen column of the button
 *
 * $SYNTAX$
 * xBool           RadioButtoSetCol( RadioButto *radioButto, int col );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 * `col`        - the screen column of the button.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The button and caption use independent coordinates. The setter stores the supplied value directly. Call `RadioButtoDisplay()` to draw at the updated position.
 *
 * $SEEALSO$
 * RadioButtoGetCol, RadioButtoSetRow, RadioButtoDisplay
 *
 * $DOCEND$
 */
