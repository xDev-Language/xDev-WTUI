/*
 * $DOC$
 * $NAME$
 * RadioGroupPrevItem
 *
 * $ONELINER$
 * Select the previous button in a focused radio group
 *
 * $SYNTAX$
 * xBool           RadioGroupPrevItem( RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The previous position precedes the current one in list order and wraps from the first button to the last. With no selection, it selects the first button. An empty or unfocused group returns `T` without changing the selection.
 *
 * $SEEALSO$
 * RadioGroupNextItem, RadioGroupSelect, RadioGroupGetBuffer, RadioGroupSetFocus
 *
 * $DOCEND$
 */
