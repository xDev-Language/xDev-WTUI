/*
 * $DOC$
 * $NAME$
 * RadioButtoKillFocus
 *
 * $ONELINER$
 * Remove input focus from the radio button
 *
 * $SYNTAX$
 * xBool           RadioButtoKillFocus( RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * When the button has focus, this clears the focus flag, calls the focus callback if set, then redraws the button with the unfocused colors. Repeated calls on an unfocused button succeed without a focus transition.
 *
 * $SEEALSO$
 * RadioButtoSetFocus, RadioButtoGetHasFocus, RadioButtoSetFBlock, RadioButtoDisplay
 *
 * $DOCEND$
 */
