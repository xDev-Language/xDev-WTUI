/*
 * $DOC$
 * $NAME$
 * RadioButtoSetFocus
 *
 * $ONELINER$
 * Give input focus to the radio button
 *
 * $SYNTAX$
 * xBool           RadioButtoSetFocus( RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioButto` - the radio button.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * On gaining focus, the button sets the focus flag, redraws itself in the focused colors and then calls the focus callback if set. Repeated calls on a focused button succeed without a focus transition. Use the group's focus methods to coordinate the focus of its buttons and manage the cursor shape.
 *
 * $SEEALSO$
 * RadioButtoKillFocus, RadioButtoGetHasFocus, RadioButtoSetFBlock, RadioButtoDisplay
 *
 * $DOCEND$
 */
