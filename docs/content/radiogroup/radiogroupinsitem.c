/*
 * $DOC$
 * $NAME$
 * RadioGroupInsItem
 *
 * $ONELINER$
 * Insert a radio button before an existing position
 *
 * $SYNTAX$
 * xBool           RadioGroupInsItem( RadioGroup *radioGroup, int position, RadioButto *radioButto );
 *
 * $ARGUMENTS$
 * `radioGroup` - the radio group.
 * `position`   - the one-based position of an existing button.
 * `radioButto` - the button to insert. `NULL` is invalid.
 *
 * $RETURNS$
 * T on success, or F if the object is NULL, radioButto is NULL or position is outside the existing item list.
 *
 * $DESCRIPTION$
 * The inserted button takes the requested list position. The buttons from there shift one position later and keep their screen coordinates. If the selected button moves, its position is adjusted. The group takes ownership on success. The caller retains ownership on failure. Use `RadioGroupAddItem()` to append or to add the first button.
 *
 * $SEEALSO$
 * RadioGroupAddItem, RadioGroupGetItem, RadioGroupDelItem, RadioGroupGetBuffer
 *
 * $DOCEND$
 */
