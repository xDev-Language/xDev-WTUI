/*
 * $DOC$
 * $NAME$
 * RadioGroupDelItem
 *
 * $ONELINER$
 * Remove and release a radio button from the group
 *
 * $SYNTAX$
 * xBool           RadioGroupDelItem( RadioGroup *radioGroup, int position );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `position`   - the one-based position of the button to remove.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or position is outside the item list.
 *
 * $DESCRIPTION$
 * The group frees the removed button and shifts subsequent entries one position earlier in the list. Buttons retain their screen coordinates.
 *
 * Deleting an item before the selected one preserves the selected button and adjusts its position. Deleting the selected button clears the selection to `0`.
 *
 * $SEEALSO$
 * RadioGroupGetItem, RadioGroupInsItem, RadioGroupGetBuffer, RadioGroupGetItemCount
 *
 * $DOCEND$
 */
