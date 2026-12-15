/*
 * $DOC$
 * $NAME$
 * RadioGroupNextItem
 *
 * $ONELINER$
 * Select the next button in a focused radio group
 *
 * $SYNTAX$
 * xBool           RadioGroupNextItem( RadioGroup *radioGroup );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL.
 *
 * $DESCRIPTION$
 * The next position follows the current one in list order and wraps from the last button to the first. With no selection, it selects the first button. An empty or unfocused group returns `T` without changing the selection.
 *
 * $SEEALSO$
 * RadioGroupPrevItem, RadioGroupSelect, RadioGroupGetBuffer, RadioGroupSetFocus
 *
 * $DOCEND$
 */
