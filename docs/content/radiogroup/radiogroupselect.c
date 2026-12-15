/*
 * $DOC$
 * $NAME$
 * RadioGroupSelect
 *
 * $ONELINER$
 * Select a radio button by its position in the group
 *
 * $SYNTAX$
 * xBool           RadioGroupSelect( RadioGroup *radioGroup, int position );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `position`   - the one-based position of an existing button, or 0 for no selection.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or position is outside the item list.
 *
 * $DESCRIPTION$
 * The group unselects the previous button, selects the requested button and redraws both as applicable. It updates the stored group position after handling the buttons. The button state callbacks can run during the change. Selecting the current position succeeds without another transition.
 *
 * The C method also works before the group receives focus, so the application can initialize the selection before accepting input. A position of `0` unselects the selected button and leaves none selected, as for a Get whose variable chooses no button.
 *
 * $SEEALSO$
 * RadioGroupGetBuffer, RadioGroupGetItem, RadioGroupNextItem, RadioGroupPrevItem, RadioButtoSelect
 *
 * $DOCEND$
 */
