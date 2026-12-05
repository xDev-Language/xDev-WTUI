/*
 * $DOC$
 * $NAME$
 * RadioGroupAddItem
 *
 * $ONELINER$
 * Append a radio button to the group
 *
 * $SYNTAX$
 * xBool           RadioGroupAddItem( RadioGroup *radioGroup, RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `radioButto` - the button to append. `NULL` is invalid.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL or radioButto is NULL.
 *
 * $DESCRIPTION$
 * On success the group takes ownership of the button. The caller retains ownership on failure. Create an unselected button with `RadioButtoNew()` and use `RadioGroupSelect()` to select it in the group.
 *
 * $SEEALSO$
 * RadioGroupInsItem, RadioGroupSelect, RadioGroupFree, RadioButtoNew
 *
 * $DOCEND$
 */
