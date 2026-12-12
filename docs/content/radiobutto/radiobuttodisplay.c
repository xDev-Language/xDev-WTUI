/*
 * $DOC$
 * $NAME$
 * RadioButtoDisplay
 *
 * $ONELINER$
 * Draw the radio button and its caption
 *
 * $SYNTAX$
 * xBool           RadioButtoDisplay( RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The button uses three cells. Its delimiters and mark share one color from entries 1 through 4, selected according to its selection and focus state. The caption uses color 5 and its accelerator uses color 6 or 7 according to focus.
 *
 * The caption is drawn at its own coordinates. The accelerator marker is removed from the displayed caption. The cursor is placed on the middle cell of the button at `row, col + 1`.
 *
 * $SEEALSO$
 * RadioButtoSetColorSpec, RadioButtoSetStyle, RadioButtoSetFocus, RadioButtoHitTest, SetPos
 *
 * $DOCEND$
 */
