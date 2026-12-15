/*
 * $DOC$
 * $NAME$
 * RadioGroupGetItem
 *
 * $ONELINER$
 * Return the radio button at a given position
 *
 * $SYNTAX$
 * RadioButto     *RadioGroupGetItem( const RadioGroup *radioGroup, int position );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `position`   - the one-based position of an existing button.
 *
 * $RETURNS$
 * The button at position, or NULL if the object is NULL or position is outside the item list.
 *
 * $DESCRIPTION$
 * The group retains ownership of the returned button. Use its `RadioButto` setters to change attributes such as its caption. Change the group's selection with `RadioGroupSelect()`.
 *
 * $SEEALSO$
 * RadioGroupGetItemCount, RadioGroupSelect, RadioGroupDelItem, RadioButtoSetCaption
 *
 * $DOCEND$
 */
